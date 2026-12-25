# Alpine

A game engine for 2D and 3D, written in [Tempra](https://github.com/AlpineCone/Tempra). It has just begun, and there is nothing to make games with yet.

| Folder | What is in it |
|---|---|
| `source` | The engine: `app` (window and time), `graphics`, `input`, `sound`, `maths`, and `shading`, the compiler for shaders |
| `native` | The few parts that cannot be Tempra: Metal, WebGPU, and the way to Vulkan |
| `android` | The app around a game on Android |
| `tools` | Makes that app, and the way to Vulkan |
| `tests/scene` | One moving scene with sound, which runs on every system |
| `tests/shaders` | Compares what shaders draw on different graphics systems |
| `experiments` | Programs that answered questions before the engine was built |

## Trying the scene

```
tempra vendor https://github.com/AlpineCone/TempraPackages main sdl
cd tests/scene
tempra run -O2
```

The arrow keys or dragging move the camera, and Space rings a bell. `tempra build -O2 --target web` makes a page of it, which needs a server and a browser with WebGPU.

For Android, `tempra build -O2 --target arm64-android` makes a library, and `tools/android.py` an app out of it. That one needs Google's SDK for Android.

## How a game uses it

A game has a `Game` with three methods, and gives it to `app.run`. `start` loads what the game needs. `update` runs 60 times a second on every computer. `draw` runs for every picture, and gets how far the time is between two steps, so that everything moves smoothly. [tests/scene/source/main.tempra](tests/scene/source/main.tempra) shows all of it.

Shaders are written in Alpine's own language, once for all systems. They are compiled when the program starts. The systems are Vulkan on Windows, Linux and Android, Metal on macOS and iOS, and WebGPU in browsers.
