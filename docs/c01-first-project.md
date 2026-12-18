# C1 · Your first CMakeLists.txt

Your work: `exercises/cmake/c01_first_project/` · Answer key: `code/cmake/c01_first_project/`

Part C is about the build system: by its end, nothing in this book's own build is magic. Each chapter here is a small project of its own. The C++ is given; **the CMake is your exercise**.

> **Your turn.** `exercises/cmake/c01_first_project/` holds a `main.cpp` and nothing else. Write the `CMakeLists.txt` next to it.
>
> **Behaviour:** `cmake --build` produces a program called `hello` that prints `Hello from CMake`.
>
> **Check:**
>
> ```sh
> cmake -S exercises/cmake/c01_first_project -B build/c01
> cmake --build build/c01
> ./build/c01/hello
> ```
>
> **You'll need:** three commands, `cmake_minimum_required`, `project` and `add_executable`. Peek at the answer key last.

## What you need

- A C++ compiler: **GCC 13+**, **Clang 17+** or **MSVC 2022**
- **CMake 3.21+**
- **git** (later chapters use it to fetch GoogleTest)

Check:

```sh
cmake --version
g++ --version   # or clang++
```

## Why a build system at all?

You could compile `main.cpp` by hand: `g++ -std=c++20 main.cpp -o hello`. That's fine for one file. With ten files, three libraries, warnings, a test framework and two compilers it isn't, and the command differs on every platform (MSVC doesn't even spell its flags the same way).

CMake doesn't compile anything itself. You describe **what** to build in `CMakeLists.txt`, and CMake writes the real build files for whatever tool your machine has (Makefiles, Ninja, a Visual Studio solution). That tool is called the **generator**.

## Red

Before writing anything, try it:

```sh
cmake -S exercises/cmake/c01_first_project -B build/c01
```

```text
CMake Error: The source directory ".../exercises/cmake/c01_first_project" does not appear to contain CMakeLists.txt.
```

Red. CMake looks for exactly that file name, capital C, capital L.

## Green

```cmake
cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

add_executable(hello main.cpp)
```

Line by line:

- `cmake_minimum_required(VERSION 3.21)` must come first. It says which CMake behaviour you expect, so a newer CMake stays compatible with your file instead of guessing.
- `project(hello LANGUAGES CXX)` names the project and says it is C++ only. This is when CMake finds your compiler.
- `add_executable(hello main.cpp)` declares a **target**: a thing to build (here a program called `hello`) and the sources it is built from.

## Two steps: configure, then build

```sh
cmake -S exercises/cmake/c01_first_project -B build/c01   # configure
cmake --build build/c01                                   # build
```

**Configure** (`cmake -S <source> -B <build>`) reads `CMakeLists.txt`, finds the compiler and writes build files into the build folder:

```text
-- The CXX compiler identification is GNU 13.3.0
-- Detecting CXX compiler ABI info - done
-- Configuring done (0.2s)
-- Generating done (0.0s)
-- Build files have been written to: .../build/c01
```

**Build** (`cmake --build <build>`) runs the generator's tool to compile and link:

```text
[ 50%] Building CXX object CMakeFiles/hello.dir/main.cpp.o
[100%] Linking CXX executable hello
[100%] Built target hello
```

Run `./build/c01/hello` (on Windows, `build\c01\Debug\hello.exe`). Green.

You only configure again when you change `CMakeLists.txt`, and even then `cmake --build` notices and does it for you. Day to day you only run the build step.

## Out-of-source builds

`-S` is the source folder and `-B` is the build folder, and they are different on purpose. Everything CMake and the compiler produce goes into `build/`. Your source tree stays clean, `git status` stays quiet (`build/` is in `.gitignore`), and you can wipe a build with `rm -rf build/c01` without losing anything. Keep several build folders side by side (debug, release, another compiler) from the same source.

The build folder also holds `CMakeCache.txt`: the answers CMake worked out during configure (which compiler, which options). If a build gets confused, deleting the build folder is always safe.

## Break it on purpose

Make each change, one at a time, run configure and build, and read the message. Then undo it.

- Misspell `main.cpp` in `add_executable`. Which step fails, configure or build?
- Delete the `project(...)` line. CMake still works, but warns you. What does it say?
- Rename `CMakeLists.txt` to `CMakeLists.txt.bak` and configure again with the same `-B` folder. Then delete `build/c01` and try once more. Why are the two messages different?

## What you learned

- `CMakeLists.txt` describes **targets**; CMake generates the real build files.
- **Configure** (`-S`, `-B`) once, **build** (`--build`) every time.
- Keep builds out of the source tree; deleting a build folder is always safe.

## Exercises

1. Add a second program `goodbye` from a new `goodbye.cpp` in the same `CMakeLists.txt`. Build only it with `cmake --build build/c01 --target goodbye`.
2. Configure with the Ninja generator instead, if you have it: `cmake -S … -B build/c01-ninja -G Ninja`. What files appear in the build folder?

Next: [C2 · Libraries and targets](c02-libraries-and-targets.md).
