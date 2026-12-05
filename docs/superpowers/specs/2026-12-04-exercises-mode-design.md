# Exercises mode: Design

Approved by Matthew in conversation, 2026-12-04 (items 1, 2, 4, 5 of the proposal; item 3, the mutant check, is deferred).

## Intent and why
The goal of the book is to learn TDD in C++ with GoogleTest and CMake, and above all to learn to write *meaningful tests*. The current repo hands the reader finished tests and says "rebuild the implementation", which skips the hardest half of TDD. The reader must write the tests.

## Goals
- A reader starts each chapter from nothing and writes the test first.
- The finished chapters stay available as an answer key.
- Each chapter helps the reader judge whether their own tests are meaningful.

## Non-goals / anti-goals
- No mutant (deliberately-broken solution) infrastructure now; it is a possible follow-up.
- Anti-goal: a fresh clone whose first `cmake --preset dev` fails or looks broken.

## Constraints
Everything in the original design (docs/superpowers/specs/2026-12-04-learn-cpp-with-tests-design.md) still holds: C++23 via `LCT_CXX_STANDARD`, GoogleTest 1.17.0, GCC 13 / Clang 18, MSVC untested.

## Decided
1. **Layout:** `code/` stays as the answer key. New `exercises/chNN_name/` holds only that chapter's `CMakeLists.txt` (same `add_chapter` call as the solution, so the file names are fixed). Chapter 00 always builds from `code/ch00_setup`.
2. **Modes:** option `LCT_SOLUTIONS` (default OFF). OFF builds chapter 00 plus `exercises/`; ON builds all of `code/`. A chapter in exercises mode whose test files don't exist yet is skipped with a status message; once a test file exists, a missing source file is a normal CMake error (that is the first red bar).
3. **Presets:** `dev` (exercises mode), `solutions` (answer key), `asan` and `tsan` inherit from `solutions`.
4. **"Your turn" box** at the top of each chapter 01-09: the behaviour in plain English, the file names to use, no test code. Learners may choose their own API names.
5. **Meaningful-test check** at the end of each chapter 01-09: a "Break it on purpose" list of manual sabotages of the learner's implementation that their tests must catch, plus a short checklist.
6. **README** rewritten around the new flow; chapter 00 and CI updated to the new presets.

## Left to the builder
Exact wording of the boxes and checklists; the specific sabotages per chapter (must be real: each one must make the shipped tests fail).

## Delivery
Zip plus a `git diff` patch that applies to the user's current GitHub repo (one squashed commit with identical file contents). The session cannot push to the user's repo.
