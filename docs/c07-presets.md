# C7 · Presets

Your work: `exercises/cmake/c07_presets/` · Answer key: `code/cmake/c07_presets/`

> **Your turn.** The folder holds the finished C6 project, `CMakeLists.txt` included. Add a `CMakePresets.json` with two configurations:
>
> - `dev`: Debug, built in `build/dev`;
> - `release`: the same, but Release, built in `build/release`.
>
> Each needs a configure, a build and a test preset, and the test presets should print a failing test's output.
>
> **Check** (from inside the folder):
>
> ```sh
> cd exercises/cmake/c07_presets
> cmake --preset release && cmake --build --preset release && ctest --preset release
> ```
>
> **You'll need:** the `configurePresets`, `buildPresets` and `testPresets` sections, `binaryDir`, `cacheVariables`, `inherits`.

By now a full build command is long: a source folder, a build folder, a build type, maybe an option or two, and the same again for `ctest`. Get one of them wrong and you quietly test a different build than you configured. Presets name the whole set.

## CMakePresets.json

It sits next to the top-level `CMakeLists.txt` and is meant to be committed: everyone who clones gets the same configurations.

```json
{
  "version": 3,
  "cmakeMinimumRequired": { "major": 3, "minor": 21, "patch": 0 },
  "configurePresets": [
    {
      "name": "dev",
      "displayName": "Debug",
      "binaryDir": "${sourceDir}/build/dev",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Debug" }
    },
    {
      "name": "release",
      "displayName": "Release",
      "inherits": "dev",
      "binaryDir": "${sourceDir}/build/release",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Release" }
    }
  ],
  "buildPresets": [
    { "name": "dev", "configurePreset": "dev" },
    { "name": "release", "configurePreset": "release" }
  ],
  "testPresets": [
    { "name": "dev", "configurePreset": "dev", "output": { "outputOnFailure": true } },
    { "name": "release", "configurePreset": "release", "output": { "outputOnFailure": true } }
  ]
}
```

- `"version": 3` is the file-format version; 3 is what CMake 3.21 understands.
- A **configure preset** replaces `-S`, `-B` and `-D`: `binaryDir` is the `-B` folder, `${sourceDir}` is the folder this file is in, and `cacheVariables` are the `-D`s.
- `inherits` copies another preset and overrides what you list. `release` only changes two things.
- A **build preset** and a **test preset** point at a configure preset, so the three commands always agree on the folder.
- `"outputOnFailure": true` is `--output-on-failure`, so you never forget it.

## Using them

```sh
cmake --list-presets           # what's available
cmake --preset dev             # configure
cmake --build --preset dev     # build
ctest --preset dev             # test
```

Presets only work from the folder that holds `CMakePresets.json`. You can still add to them on the command line: `cmake --preset dev -DHELLO_WARNINGS_AS_ERRORS=ON`.

If you have personal settings (a compiler path, a different generator), put them in `CMakeUserPresets.json`: same format, can `inherit` the shared ones, and isn't committed.

## Break it on purpose

- Give `release` no `binaryDir` of its own (delete the line). Configure `dev`, then `release`. Which folder does `release` use, and what happened to your Debug build?
- Misspell `configurePreset` in a build preset. When does CMake complain: at `--preset`, or at `--build --preset`?
- Run `cmake --preset dev` from the repository root instead of the chapter folder.

## What you learned

- `CMakePresets.json` names complete configurations; commit it.
- Configure, build and test presets keep the three commands pointed at the same folder.
- `inherits` for variations; `CMakeUserPresets.json` for personal ones.

## Exercises

1. Add an `asan` preset that inherits `dev` and builds in `build/asan`. Set `CMAKE_CXX_FLAGS` to `-fsanitize=address,undefined -fno-omit-frame-pointer` in its `cacheVariables` (GCC/Clang only), and give it build and test presets.
2. Open this book's own `CMakePresets.json`. You can now read all of it. Which preset does `asan` inherit from?

Next: [C8 · How this book is built](c08-this-books-build.md).
