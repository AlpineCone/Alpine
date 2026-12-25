# Experiments

Small programs that answer questions before the engine is built. They are not part of it.

| Folder | Question | Answer |
|---|---|---|
| [`storage`](storage) | Does storing game objects read well in Tempra, and is it as fast as in C++? | Yes to both |
| [`shaders`](shaders) | Can one shader, written in Alpine's language, run on Vulkan, Metal and WebGPU? | Yes, more than 99.8% of the points differ by at most one step of 255 |
| [`scripts`](scripts) | Can a script be changed as text and as nodes without losing anything, and act the same as bytecode and as native code? | Yes to both |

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

## Scripts

`read.tempra` and `write.tempra` turn the text of a script into a tree and back, with all comments. They know the whole language. `graph.tempra` turns the tree into nodes with wires and back, and has the changes that a node editor makes.

`check.tempra` finds out what every name and value is. From there on, only a part of the language works: numbers, vectors, texts, lists, functions, events and `wait`. `code.tempra` makes bytecode, `machine.tempra` runs it, and `native.tempra` writes Tempra code. Both use the functions in `world.tempra`, which also has the loop that runs the scripts of all objects.

`python3 test.py <path of tempra> 3` checks all of this. `generate.py` writes random scripts, and `compare.tempra` runs each one both ways.

A script keeps its place when it is replaced while it runs: fields keep their values by name and type, and a handler that waits goes on if nothing in it has changed. `run_test.tempra` shows the rules.

The speed on one core, with Lua 5.4 (`speed.lua`) for comparison:

| | Bytecode | Native code | Lua |
|---|---|---|---|
| Fibonacci number 32, 7 million calls | 120 ms | 16 ms | 106 ms |
| Primes below a million | 39 ms | 7 ms | 57 ms |
| 3 million steps with fractions | 52 ms | 11 ms | 39 ms |
| `update` of 10,000 objects | 1.4 ms | 0.13 ms | |

```
tempra build -o export export.tempra
./export ../samples/speed.ridge made.tempra
tempra build -O3 --dynamic -o bench bench.tempra
./bench ../samples/speed.ridge
```
