// Draws the test scene with WebGPU in Chromium: node web.js <compiled shader without its ending> <file for the points>
const fs = require("fs");
const http = require("http");
const { chromium } = require("playwright");

const [shader, picture] = process.argv.slice(2);
const read = (ending) => fs.readFileSync(`${shader}.${ending}`);

async function draw({ code, blocks, tracks, size }) {
  const adapter = await navigator.gpu.requestAdapter();
  const device = await adapter.requestDevice();
  const problems = [];
  device.addEventListener("uncapturederror", (event) => problems.push(event.error.message));
  const module = device.createShaderModule({ code });
  problems.push(...(await module.getCompilationInfo()).messages.map((it) => `${it.lineNum}: ${it.message}`));
  const visibility = GPUShaderStage.VERTEX | GPUShaderStage.FRAGMENT;
  const layout = device.createBindGroupLayout({
    entries: [
      { binding: 0, visibility, buffer: {} },
      { binding: 1, visibility, buffer: {} },
      { binding: 2, visibility, sampler: {} },
      { binding: 3, visibility, texture: {} },
    ],
  });
  const pipeline = device.createRenderPipeline({
    layout: device.createPipelineLayout({ bindGroupLayouts: [layout] }),
    vertex: { module },
    fragment: { module, targets: [{ format: "rgba8unorm" }] },
    primitive: { cullMode: "none" },
    depthStencil: { format: "depth32float", depthWriteEnabled: true, depthCompare: "less" },
  });
  const buffers = blocks.map((numbers) => {
    const buffer = device.createBuffer({ size: numbers.length, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
    device.queue.writeBuffer(buffer, 0, new Uint8Array(numbers));
    return { buffer };
  });
  const target = (format, usage, extent = [size, size]) => device.createTexture({ size: extent, format, usage });
  const texture = target("rgba8unorm", GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST, [64, 64]);
  device.queue.writeTexture({ texture }, new Uint8Array(tracks), { bytesPerRow: 256 }, [64, 64]);
  const smooth = { magFilter: "linear", minFilter: "linear", addressModeU: "repeat", addressModeV: "repeat" };
  const entries = [buffers[0], buffers[1], device.createSampler(smooth), texture.createView()];
  const group = device.createBindGroup({ layout, entries: entries.map((resource, binding) => ({ binding, resource })) });
  const color = target("rgba8unorm", GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC);
  const depth = target("depth32float", GPUTextureUsage.RENDER_ATTACHMENT);
  const encoder = device.createCommandEncoder();
  const pass = encoder.beginRenderPass({
    colorAttachments: [{ view: color.createView(), clearValue: [0.62, 0.76, 0.93, 1], loadOp: "clear", storeOp: "store" }],
    depthStencilAttachment: { view: depth.createView(), depthClearValue: 1, depthLoadOp: "clear", depthStoreOp: "discard" },
  });
  pass.setPipeline(pipeline);
  pass.setBindGroup(0, group);
  pass.draw(64 * 64 * 6);
  pass.end();
  const result = device.createBuffer({ size: size * size * 4, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
  encoder.copyTextureToBuffer({ texture: color }, { buffer: result, bytesPerRow: size * 4 }, [size, size]);
  device.queue.submit([encoder.finish()]);
  await result.mapAsync(GPUMapMode.READ);
  const bytes = new Uint8Array(result.getMappedRange());
  let text = "";
  for (let i = 0; i < bytes.length; i += 32768) {
    text += String.fromCharCode(...bytes.subarray(i, i + 32768));
  }
  return { problems, pixels: btoa(text) };
}

(async () => {
  const server = http.createServer((_, answer) => answer.setHeader("content-type", "text/html").end("<!doctype html>")).listen(0);
  const browser = await chromium.launch({ args: ["--enable-unsafe-webgpu", "--enable-features=Vulkan", "--use-webgpu-adapter=swiftshader"] });
  try {
    const page = await browser.newPage();
    await page.goto(`http://127.0.0.1:${server.address().port}/`);
    const blocks = [[...read("frame")], [...read("material")]];
    const input = { code: read("wgsl").toString(), blocks, tracks: [...read("tracks")], size: 512 };
    const { problems, pixels } = await page.evaluate(draw, input);
    problems.forEach((it) => console.error(it));
    fs.writeFileSync(picture, Buffer.from(pixels, "base64"));
    process.exitCode = problems.length === 0 ? 0 : 1;
  } finally {
    await browser.close();
    server.close();
  }
})();
