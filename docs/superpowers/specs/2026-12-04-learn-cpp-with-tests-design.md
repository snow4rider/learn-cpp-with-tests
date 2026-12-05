# Learn C++ with Tests: Design

Approved by Matthew in conversation, 2026-12-04.

## Intent and why
A fun, self-paced TDD book for modern C++, CMake and GoogleTest, modelled on *Learn Go with Tests* (quii.gitbook.io/learn-go-with-tests). It is for Matthew's own enjoyment first, not for work. He is an intermediate C++ developer. His work codebase is MISRA C++:2008 and is explicitly out of scope.

## Goals
- Each chapter teaches one C++ idea through red, green, refactor, with the failing output shown.
- Every chapter's code compiles and passes, and is verified from a clean clone.
- Chapters take about 30 minutes each. The tone is playful and short.

## Non-goals / anti-goals
- No MISRA or C++03 guidance. No rendered web book (mdBook, GitBook). No `std::print`.
- Anti-goal: a book whose code does not build, or whose chapters read like corporate training.

## Constraints
- C++23 via one CMake variable (`LCT_CXX_STANDARD`, default 23). Only chapter 05 needs C++23 (`std::expected`). The rest must compile on C++20.
- Verified on GCC 13 and Clang 18. MSVC is untested and must be stated as such.
- GoogleTest 1.17.0 via `FetchContent`.

## Approaches
A) Markdown chapters plus a runnable project per chapter (chosen). B) A plus a rendered site: rejected, extra toolchain and not runnable. C) A single web page: rejected, nothing compiles.

## Decided
- Layout: `docs/NN-name.md` paired with `code/chNN_name/`. Top-level `CMakeLists.txt`, `CMakePresets.json` (`dev`, `asan`), CI workflow, `README.md`, `docs/SUMMARY.md`.
- Chapters: 00 setup, 01 integers, 02 iteration, 03 vectors and span, 04 shapes (virtual, parameterized tests), 05 wallet (references, `expected`), 06 maps, 07 dependency injection, 08 mocking (gMock), 09 concurrency (`std::async`), 10 tooling (sanitizers, clang-tidy, CI).
- Each chapter ends with a few exercises.

## Left to the builder
Exact prose, the exercise content, and small API details inside each chapter.
