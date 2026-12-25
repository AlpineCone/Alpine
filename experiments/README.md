# Experiments

Small programs that answer questions before the engine is built. They are not part of it.

| Folder | Question | Answer |
|---|---|---|
| [`storage`](storage) | Does storing game objects read well in Tempra, and is it as fast as in C++? | Yes to both |
| [`shaders`](shaders) | Can one shader, written in Alpine's language, run on Vulkan, Metal and WebGPU? | See there |

## Storage

`storage.tempra` keeps objects with the same kinds of components in one table. `systems.tempra` runs systems at the same time if they do not touch the same components, on the threads of `workers.tempra`. `game.tempra` has five systems and a test that the result does not depend on the number of threads.

```
tempra test game.tempra
tempra build -O2 bench.tempra
clang++ -O2 -std=c++20 -o benchcpp bench.cpp
```

`saving.tempra` shows how the declaration of a component is enough to save it and to list its properties.

The overloads for up to four components are written out one by one, because Tempra has no functions with any number of type parameters.

## Shaders

`source/` is a compiler for the part of Alpine's language that graphics cards can run. It writes WGSL for browsers, SPIR-V for Vulkan and the language of Metal, and uses no other tool for that.

`samples/snow.ridge` is what a game would contain, and `forward.ridge` and `library.ridge` what the engine adds. `samples/everything.ridge` uses the rest of the language.

`python3 test.py <path of tempra>` compiles both, draws them with WebGPU in Chromium and with Vulkan, and compares the pictures. A workflow draws them with Metal on a Mac, from the files in `compiled/`.
