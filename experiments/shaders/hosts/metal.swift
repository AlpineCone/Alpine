// Draws the test scene with Metal, without a window: metal <compiled shader without its ending> <file for the points>
import Foundation
import Metal

let size = 512
let device = MTLCreateSystemDefaultDevice() ?? MTLCopyAllDevices()[0]
print(device.name)

func read(_ ending: String) throws -> Data {
    try Data(contentsOf: URL(fileURLWithPath: "\(CommandLine.arguments[1]).\(ending)"))
}

func buffer(_ name: String) throws -> MTLBuffer {
    let data = try read(name)
    return data.withUnsafeBytes { device.makeBuffer(bytes: $0.baseAddress!, length: data.count)! }
}

func image(_ side: Int, _ format: MTLPixelFormat, _ usage: MTLTextureUsage, _ storage: MTLStorageMode) -> MTLTexture {
    let wanted = MTLTextureDescriptor.texture2DDescriptor(pixelFormat: format, width: side, height: side, mipmapped: false)
    wanted.usage = usage
    wanted.storageMode = storage
    return device.makeTexture(descriptor: wanted)!
}

let code = String(decoding: try read("metal"), as: UTF8.self)
let library = try device.makeLibrary(source: code, options: nil)
let request = MTLRenderPipelineDescriptor()
request.vertexFunction = library.makeFunction(name: "corner")
request.fragmentFunction = library.makeFunction(name: "pixel")
request.colorAttachments[0].pixelFormat = .rgba8Unorm
request.depthAttachmentPixelFormat = .depth32Float
let pipeline = try device.makeRenderPipelineState(descriptor: request)
let depthRequest = MTLDepthStencilDescriptor()
depthRequest.depthCompareFunction = .less
depthRequest.isDepthWriteEnabled = true
let smooth = MTLSamplerDescriptor()
smooth.minFilter = .linear
smooth.magFilter = .linear
smooth.sAddressMode = .repeat
smooth.tAddressMode = .repeat

let tracks = image(64, .rgba8Unorm, .shaderRead, .shared)
try read("tracks").withUnsafeBytes {
    tracks.replace(region: MTLRegionMake2D(0, 0, 64, 64), mipmapLevel: 0, withBytes: $0.baseAddress!, bytesPerRow: 256)
}
let color = image(size, .rgba8Unorm, .renderTarget, .shared)
let depth = image(size, .depth32Float, .renderTarget, .private)
let pass = MTLRenderPassDescriptor()
pass.colorAttachments[0].texture = color
pass.colorAttachments[0].loadAction = .clear
pass.colorAttachments[0].storeAction = .store
pass.colorAttachments[0].clearColor = MTLClearColor(red: 0.62, green: 0.76, blue: 0.93, alpha: 1)
pass.depthAttachment.texture = depth
pass.depthAttachment.loadAction = .clear
pass.depthAttachment.clearDepth = 1

let commands = device.makeCommandQueue()!.makeCommandBuffer()!
let encoder = commands.makeRenderCommandEncoder(descriptor: pass)!
encoder.setRenderPipelineState(pipeline)
encoder.setDepthStencilState(device.makeDepthStencilState(descriptor: depthRequest)!)
let blocks = [try buffer("frame"), try buffer("material")]
let sampler = device.makeSamplerState(descriptor: smooth)!
for (i, block) in blocks.enumerated() {
    encoder.setVertexBuffer(block, offset: 0, index: i)
    encoder.setFragmentBuffer(block, offset: 0, index: i)
}
encoder.setVertexSamplerState(sampler, index: 0)
encoder.setFragmentSamplerState(sampler, index: 0)
encoder.setVertexTexture(tracks, index: 0)
encoder.setFragmentTexture(tracks, index: 0)
encoder.drawPrimitives(type: .triangle, vertexStart: 0, vertexCount: 64 * 64 * 6)
encoder.endEncoding()
commands.commit()
commands.waitUntilCompleted()
if let error = commands.error {
    throw error
}
var points = [UInt8](repeating: 0, count: size * size * 4)
color.getBytes(&points, bytesPerRow: size * 4, from: MTLRegionMake2D(0, 0, size, size), mipmapLevel: 0)
try Data(points).write(to: URL(fileURLWithPath: CommandLine.arguments[2]))
