// Draws with WebGPU. source/graphics/outside.tempra calls these functions, and native/metal.m has
// the same ones.

const drawNumbers = 8; // A `Draw` there: shader, first texture, corners, copies, and four places.

export default async function (web) {
  const adapter = await navigator.gpu?.requestAdapter({ powerPreference: "high-performance" });
  if (!adapter) {
    throw new Error("This browser cannot draw the game, because it has no WebGPU. A newer one can.");
  }
  const device = await adapter.requestDevice();
  device.lost.then(({ message }) => web.fail(new Error(`the graphics card is gone: ${message}`)));
  device.addEventListener("uncapturederror", ({ error }) => web.fail(error));
  const queue = device.queue;
  const format = navigator.gpu.getPreferredCanvasFormat();
  const visibility = GPUShaderStage.VERTEX | GPUShaderStage.FRAGMENT;
  const repeat = { addressModeU: "repeat", addressModeV: "repeat" };
  const sampler = device.createSampler({ magFilter: "linear", minFilter: "linear", ...repeat });
  const shaders = [];
  const textures = [];
  const groups = new Map(); // Which numbers and textures belong together, for each combination that was needed.
  let context = null;
  let depth = null;
  let numbers = null;
  let sky = [0, 0, 0, 1];

  function groupFor(shader, used) {
    const name = `${shader.number}:${used.join()}`;
    let group = groups.get(name);
    if (group === undefined) {
      const blocks = shader.blockSizes.map((size) => ({ buffer: numbers, size }));
      const resources = [...blocks, sampler, ...used.map((number) => textures[number])];
      const entries = resources.map((resource, binding) => ({ binding, resource }));
      group = device.createBindGroup({ layout: shader.layout, entries });
      groups.set(name, group);
    }
    return group;
  }

  /// Copies what the page shows now, which is the same picture until the browser draws the next one.
  function takePhoto(width, height, points) {
    const copy = new OffscreenCanvas(width, height).getContext("2d");
    copy.drawImage(context.canvas, 0, 0);
    web.bytes(points, width * height * 4).set(copy.getImageData(0, 0, width, height).data);
  }

  return {
    alpineStart() {
      context = document.querySelector("canvas").getContext("webgpu");
      context.configure({ device, format, alphaMode: "opaque" });
    },

    alpineAddShader(code, length, sizes, blocks, textureCount) {
      const blockSizes = [...new Uint32Array(web.memory, sizes >>> 0, blocks)];
      const entries = [
        ...blockSizes.map((minBindingSize) => ({ buffer: { hasDynamicOffset: true, minBindingSize } })),
        { sampler: {} },
        ...Array(textureCount).fill({ texture: {} }),
      ].map((entry, binding) => ({ binding, visibility, ...entry }));
      const layout = device.createBindGroupLayout({ entries });
      const module = device.createShaderModule({ code: web.text(code, length) });
      const pipeline = device.createRenderPipeline({
        layout: device.createPipelineLayout({ bindGroupLayouts: [layout] }),
        vertex: { module },
        fragment: { module, targets: [{ format }] },
        depthStencil: { format: "depth32float", depthWriteEnabled: true, depthCompare: "less" },
      });
      shaders.push({ number: shaders.length, pipeline, layout, blockSizes, textureCount });
      return shaders.length - 1;
    },

    alpineAddTexture(width, height, points) {
      const usage = GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST;
      const texture = device.createTexture({ size: [width, height], format: "rgba8unorm", usage });
      queue.writeTexture({ texture }, web.bytes(points, width * height * 4), { bytesPerRow: width * 4 }, [width, height]);
      textures.push(texture.createView());
      return textures.length - 1;
    },

    alpineSend(address, length) {
      if (numbers === null || numbers.size < length) {
        numbers?.destroy();
        const size = Math.max(65536, (length >>> 0) * 2);
        numbers = device.createBuffer({ size, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
        groups.clear();
      }
      queue.writeBuffer(numbers, 0, web.bytes(address, length));
    },

    alpineSetSky(...color) {
      sky = color;
    },

    alpineShow(width, height, draws, count, textureNumbers, photo) {
      const { canvas } = context;
      if (canvas.width !== width || canvas.height !== height) {
        return false; // The page has another size since the picture has begun.
      }
      if (depth === null || depth.width !== width || depth.height !== height) {
        depth?.destroy();
        const usage = GPUTextureUsage.RENDER_ATTACHMENT;
        depth = device.createTexture({ size: [width, height], format: "depth32float", usage });
      }
      const encoder = device.createCommandEncoder();
      const view = context.getCurrentTexture().createView();
      const pass = encoder.beginRenderPass({
        colorAttachments: [{ view, clearValue: sky, loadOp: "clear", storeOp: "store" }],
        depthStencilAttachment: { view: depth.createView(), depthClearValue: 1, depthLoadOp: "clear", depthStoreOp: "discard" },
      });
      const list = new Uint32Array(web.memory, draws >>> 0, count * drawNumbers);
      let before = null;
      for (let i = 0; i < list.length; i += drawNumbers) {
        const shader = shaders[list[i]];
        if (shader !== before) {
          pass.setPipeline(shader.pipeline);
          before = shader;
        }
        const first = (textureNumbers >>> 0) + list[i + 1] * 4;
        const used = shader.textureCount === 0 ? [] : [...new Uint32Array(web.memory, first, shader.textureCount)];
        pass.setBindGroup(0, groupFor(shader, used), list, i + 4, shader.blockSizes.length);
        pass.draw(list[i + 2], list[i + 3]);
      }
      pass.end();
      queue.submit([encoder.finish()]);
      if (photo !== 0) {
        takePhoto(width, height, photo);
      }
      return true;
    },
  };
}
