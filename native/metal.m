// Draws with Metal, on macOS and iOS. source/graphics/outside.tempra calls these functions, and
// native/web.js has the same ones.
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum
{
    framesAtOnce = 3,
    mostBlocks = 4,
};

/// As in source/graphics/backend.tempra.
typedef struct Draw
{
    uint32_t shader;
    uint32_t firstTexture;
    uint32_t corners;
    uint32_t copies;
    uint32_t places[mostBlocks];
} Draw;

@interface AlpineShader : NSObject
@property id<MTLRenderPipelineState> pipeline;
@property NSUInteger blocks;
@property NSUInteger textures;
@end

@implementation AlpineShader
@end

static CAMetalLayer* window;
static id<MTLDevice> device;
static id<MTLCommandQueue> queue;
static id<MTLDepthStencilState> depthRule;
static id<MTLSamplerState> sampler;
static id<MTLTexture> depth;
static id<MTLBuffer> numbers[framesAtOnce];
static NSMutableArray<AlpineShader*>* shaders;
static NSMutableArray<id<MTLTexture>>* textures;
static dispatch_semaphore_t freeFrames;
static NSUInteger frame;
static MTLClearColor sky;

static _Noreturn void stop(const char* what, NSError* error)
{
    fprintf(stderr, "%s: %s\n", what, error == nil ? "nothing is known about it" : error.localizedDescription.UTF8String);
    abort();
}

void alpineStart(void* layer)
{
    @autoreleasepool
    {
        window = (__bridge CAMetalLayer*)layer;
        device = MTLCreateSystemDefaultDevice();
        if (device == nil)
        {
            stop("this computer has no Metal", nil);
        }
        window.device = device;
        window.pixelFormat = MTLPixelFormatBGRA8Unorm;
        window.framebufferOnly = NO; // Photos read the picture.
        window.maximumDrawableCount = framesAtOnce;
        queue = [device newCommandQueue];
        shaders = [NSMutableArray new];
        textures = [NSMutableArray new];
        freeFrames = dispatch_semaphore_create(framesAtOnce);

        MTLDepthStencilDescriptor* rule = [MTLDepthStencilDescriptor new];
        rule.depthCompareFunction = MTLCompareFunctionLess;
        rule.depthWriteEnabled = YES;
        depthRule = [device newDepthStencilStateWithDescriptor:rule];

        MTLSamplerDescriptor* smooth = [MTLSamplerDescriptor new];
        smooth.minFilter = MTLSamplerMinMagFilterLinear;
        smooth.magFilter = MTLSamplerMinMagFilterLinear;
        smooth.sAddressMode = MTLSamplerAddressModeRepeat;
        smooth.tAddressMode = MTLSamplerAddressModeRepeat;
        sampler = [device newSamplerStateWithDescriptor:smooth];
    }
}

uint32_t alpineAddShader(const char* code, size_t length, const uint32_t* blockSizes, uint32_t blocks, uint32_t textureCount)
{
    (void)blockSizes; // Metal finds them in the code.
    @autoreleasepool
    {
        NSError* error = nil;
        NSString* text = [[NSString alloc] initWithBytes:code length:length encoding:NSUTF8StringEncoding];
        id<MTLLibrary> library = [device newLibraryWithSource:text options:nil error:&error];
        if (library == nil)
        {
            stop("a shader could not be compiled", error);
        }
        MTLRenderPipelineDescriptor* request = [MTLRenderPipelineDescriptor new];
        request.vertexFunction = [library newFunctionWithName:@"corner"];
        request.fragmentFunction = [library newFunctionWithName:@"pixel"];
        request.colorAttachments[0].pixelFormat = window.pixelFormat;
        request.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        AlpineShader* shader = [AlpineShader new];
        shader.pipeline = [device newRenderPipelineStateWithDescriptor:request error:&error];
        if (shader.pipeline == nil)
        {
            stop("a shader could not be prepared", error);
        }
        shader.blocks = blocks;
        shader.textures = textureCount;
        [shaders addObject:shader];
        return (uint32_t)shaders.count - 1;
    }
}

static id<MTLTexture> makeTexture(MTLPixelFormat format, NSUInteger width, NSUInteger height, MTLTextureUsage usage)
{
    MTLTextureDescriptor* wanted = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:width height:height mipmapped:NO];
    wanted.usage = usage;
    if (usage == MTLTextureUsageRenderTarget)
    {
        wanted.storageMode = MTLStorageModePrivate;
    }
    return [device newTextureWithDescriptor:wanted];
}

uint32_t alpineAddTexture(uint32_t width, uint32_t height, const uint8_t* points)
{
    @autoreleasepool
    {
        id<MTLTexture> texture = makeTexture(MTLPixelFormatRGBA8Unorm, width, height, MTLTextureUsageShaderRead);
        [texture replaceRegion:MTLRegionMake2D(0, 0, width, height) mipmapLevel:0 withBytes:points bytesPerRow:width * 4];
        [textures addObject:texture];
        return (uint32_t)textures.count - 1;
    }
}

/// Waits until the numbers of an old picture are not needed anymore, and takes their place.
void alpineSend(const uint8_t* bytes, size_t length)
{
    dispatch_semaphore_wait(freeFrames, DISPATCH_TIME_FOREVER);
    frame = (frame + 1) % framesAtOnce;
    if (numbers[frame].length < length || numbers[frame] == nil)
    {
        numbers[frame] = [device newBufferWithLength:MAX(65536, length * 2) options:MTLResourceStorageModeShared];
    }
    memcpy(numbers[frame].contents, bytes, length);
}

void alpineSetSky(float red, float green, float blue, float alpha)
{
    sky = MTLClearColorMake(red, green, blue, alpha);
}

static void drawAll(id<MTLRenderCommandEncoder> encoder, const Draw* draws, size_t count, const uint32_t* textureNumbers)
{
    [encoder setDepthStencilState:depthRule];
    [encoder setVertexSamplerState:sampler atIndex:0];
    [encoder setFragmentSamplerState:sampler atIndex:0];
    for (NSUInteger i = 0; i < mostBlocks; ++i)
    {
        [encoder setVertexBuffer:numbers[frame] offset:0 atIndex:i];
        [encoder setFragmentBuffer:numbers[frame] offset:0 atIndex:i];
    }
    for (const Draw* draw = draws; draw != draws + count; ++draw)
    {
        AlpineShader* shader = shaders[draw->shader];
        [encoder setRenderPipelineState:shader.pipeline];
        for (NSUInteger i = 0; i < shader.blocks; ++i)
        {
            [encoder setVertexBufferOffset:draw->places[i] atIndex:i];
            [encoder setFragmentBufferOffset:draw->places[i] atIndex:i];
        }
        for (NSUInteger i = 0; i < shader.textures; ++i)
        {
            id<MTLTexture> texture = textures[textureNumbers[draw->firstTexture + i]];
            [encoder setVertexTexture:texture atIndex:i];
            [encoder setFragmentTexture:texture atIndex:i];
        }
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:draw->corners instanceCount:draw->copies];
    }
}

/// Copies the finished picture, and puts red in front of blue.
static void takePhoto(id<MTLBuffer> copy, uint32_t width, uint32_t height, uint8_t* points)
{
    const uint8_t* from = copy.contents;
    for (size_t i = 0; i < (size_t)width * height * 4; i += 4)
    {
        points[i] = from[i + 2];
        points[i + 1] = from[i + 1];
        points[i + 2] = from[i];
        points[i + 3] = from[i + 3];
    }
}

bool alpineShow(uint32_t width, uint32_t height, const Draw* draws, size_t count, const uint32_t* textureNumbers, uint8_t* photo)
{
    @autoreleasepool
    {
        window.drawableSize = CGSizeMake(width, height);
        id<CAMetalDrawable> drawable = [window nextDrawable];
        if (drawable == nil)
        {
            dispatch_semaphore_signal(freeFrames);
            return false;
        }
        if (depth.width != width || depth.height != height)
        {
            depth = makeTexture(MTLPixelFormatDepth32Float, width, height, MTLTextureUsageRenderTarget);
        }
        MTLRenderPassDescriptor* pass = [MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture = drawable.texture;
        pass.colorAttachments[0].loadAction = MTLLoadActionClear;
        pass.colorAttachments[0].storeAction = MTLStoreActionStore;
        pass.colorAttachments[0].clearColor = sky;
        pass.depthAttachment.texture = depth;
        pass.depthAttachment.loadAction = MTLLoadActionClear;
        pass.depthAttachment.storeAction = MTLStoreActionDontCare;
        pass.depthAttachment.clearDepth = 1;

        id<MTLCommandBuffer> commands = [queue commandBuffer];
        id<MTLRenderCommandEncoder> encoder = [commands renderCommandEncoderWithDescriptor:pass];
        drawAll(encoder, draws, count, textureNumbers);
        [encoder endEncoding];
        id<MTLBuffer> copy = nil;
        if (photo != NULL)
        {
            copy = [device newBufferWithLength:(NSUInteger)width * height * 4 options:MTLResourceStorageModeShared];
            id<MTLBlitCommandEncoder> copier = [commands blitCommandEncoder];
            [copier copyFromTexture:drawable.texture
                             sourceSlice:0
                             sourceLevel:0
                            sourceOrigin:MTLOriginMake(0, 0, 0)
                              sourceSize:MTLSizeMake(width, height, 1)
                                toBuffer:copy
                       destinationOffset:0
                  destinationBytesPerRow:(NSUInteger)width * 4
                destinationBytesPerImage:(NSUInteger)width * height * 4];
            [copier endEncoding];
        }
        dispatch_semaphore_t semaphore = freeFrames;
        [commands addCompletedHandler:^(id<MTLCommandBuffer> finished) {
          (void)finished;
          dispatch_semaphore_signal(semaphore);
        }];
        [commands presentDrawable:drawable];
        [commands commit];
        if (photo != NULL)
        {
            [commands waitUntilCompleted];
            takePhoto(copy, width, height, photo);
        }
        return true;
    }
}
