# Exercises Mode Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the repo a write-the-tests-first course: empty `exercises/` per chapter, the finished `code/` as an answer key, and per-chapter help for judging test quality.

**Architecture:** A top-level option `LCT_SOLUTIONS` picks which tree CMake adds. `add_chapter()` learns to skip a chapter in exercises mode while no test file exists. Prose gains a "Your turn" box and a "Break it on purpose" section per chapter.

**Tech Stack:** CMake 3.21+, GoogleTest 1.17.0, Markdown, GitHub Actions.

**Spec:** `docs/superpowers/specs/2026-12-04-exercises-mode-design.md`

## Global Constraints

- Option name `LCT_SOLUTIONS`, default `OFF`; presets `dev`, `solutions`, `asan`, `tsan` (asan/tsan inherit `solutions`).
- `exercises/chNN_name/CMakeLists.txt` is an exact copy of `code/chNN_name/CMakeLists.txt`; chapter 00 only ever builds from `code/ch00_setup`.
- No test code in a "Your turn" box. Every sabotage in a "Break it on purpose" list must be one that makes the shipped tests fail (verified by running it).
- Everything in the original design still applies (C++23 via `LCT_CXX_STANDARD`, GoogleTest `v1.17.0`, GCC 13 / Clang 18, MSVC untested).
- Chapter file names to use are the ones in each `CMakeLists.txt`.

## Review Focus

- Fresh clone, `cmake --preset dev && cmake --build --preset dev && ctest --preset dev` must succeed (chapter 00 only) and say which chapters are waiting.
- A learner who creates only `integers_test.cpp` gets a clear CMake error naming the missing source (red), not a silent skip.
- Solutions mode is unchanged: 33/33 on GCC, 30/30 on Clang.
- Switching `LCT_SOLUTIONS` on and off in the same build directory works.
- Every `code/...` or `exercises/...` path and file name named in the docs exists.

---

### Task 1: Build modes, presets, exercise stubs, CI

**Files:**
- Modify: `CMakeLists.txt`, `cmake/Chapter.cmake`, `CMakePresets.json`, `.github/workflows/ci.yml`
- Create: `exercises/ch01_integers` ... `exercises/ch09_concurrency` (each with only `CMakeLists.txt`, copied from the matching `code/` directory)

**Interfaces:**
- Produces: option `LCT_SOLUTIONS`; variable `LCT_EXERCISE` (ON while exercise directories are being added); presets `dev`, `solutions`, `asan`, `tsan` for configure, build and test.

- [ ] **Step 1: Write the check first.** Add an `LCT_EXERCISE` guard test as a failing scenario: with `exercises/ch01_integers/CMakeLists.txt` copied in and no mode switch, `cmake --preset dev` currently fails (`Cannot find source file: integers.cpp`). Run it. Expected: FAIL with that message.
- [ ] **Step 2: Top-level `CMakeLists.txt`.** Add `option(LCT_SOLUTIONS ...)`. Always add `code/ch00_setup`; add the other `code/ch*` only when `LCT_SOLUTIONS` is ON; otherwise set `LCT_EXERCISE ON` and add every `exercises/ch*`.
- [ ] **Step 3: `add_chapter` skip rule** in `cmake/Chapter.cmake`: when `LCT_EXERCISE` is ON and none of `TESTS` exists in `CMAKE_CURRENT_SOURCE_DIR`, print `message(STATUS "<name>: waiting for your test (<first test file>)")` and `return()`.
- [ ] **Step 4: Presets.** Add configure/build/test preset `solutions` (binary dir `build/solutions`, `LCT_SOLUTIONS=ON`); make `asan` and `tsan` inherit `solutions` instead of `dev`.
- [ ] **Step 5: Create the nine `exercises/` stubs** by copying each `CMakeLists.txt`.
- [ ] **Step 6: CI.** The gcc matrix becomes `[dev, solutions, asan, tsan]` (the sysctl step still applies to non-`dev`, non-`solutions`); the clang job uses `solutions`.
- [ ] **Step 7: Verify.** Run: (a) `cmake --preset dev && cmake --build --preset dev && ctest --preset dev`. Expected: configures, nine "waiting" lines, ch00 passes (1 test). (b) `cmake --preset solutions` build and test. Expected: 33/33. (c) asan and tsan presets. Expected: 33/33 each. (d) In a scratch copy, copy `code/ch01_integers/integers_test.cpp` into `exercises/ch01_integers/` only. Expected: configure fails naming the missing `integers.cpp`; then add `integers.hpp` and `integers.cpp` from the answer key. Expected: ch01 tests pass. (e) Flip `-DLCT_SOLUTIONS=ON` then `OFF` in one build dir. Expected: both configure.
- [ ] **Step 8: Commit** `build: exercises mode and solutions preset`.

### Task 2: "Your turn" boxes, sabotage lists, path lines (chapters 01-09)

**Files:** Modify `docs/01-integers.md` ... `docs/09-concurrency.md`.

**Interfaces:**
- Consumes: the file names in each `exercises/<chapter>/CMakeLists.txt`.
- Produces: in each chapter, a `> **Your turn**` blockquote right after the title block, a `## Break it on purpose` section before `## What you learned`, and a first line reading `Your work: exercises/<dir>/ · Answer key: code/<dir>/`.

- [ ] **Step 1: Write the check.** A shell loop that, for each chapter doc, greps for the three markers. Run it. Expected: FAIL for all nine.
- [ ] **Step 2: "Your turn" boxes.** Each states the behaviour in plain English (what the function or type must do, the edge and error cases to think about), the file names from the stub `CMakeLists.txt`, and "choose your own names; the chapter shows mine". No test code. Content: ch01 add (incl. negatives); ch02 repeat n times, zero, negative is invalid; ch03 sum, empty input, "sum of each group's tail"; ch04 rectangle/circle/triangle area and perimeter behind one interface; ch05 deposit/withdraw with a strong money type, overdraft refused and balance unchanged (C++23); ch06 dictionary search/add/update/remove and their failure cases; ch07 greet that works with any output stream; ch08 countdown 3-2-1-Go with injectable sleeping, where order is behaviour; ch09 check many URLs concurrently with an injected checker.
- [ ] **Step 3: "Break it on purpose" sections.** For each chapter, three to five sabotages of a *correct* implementation plus one checklist line. Examples, each of which must be verified: ch02 "return an empty string always", "ignore the count", "drop the negative-count check"; ch03 "skip the last element", "start the tail at index 0"; ch05 "let withdraw succeed on overdraft", "withdraw but forget to subtract"; ch08 "sleep after printing everything", "forget the final Go!". Verify each sabotage in a scratch copy against the shipped tests; any sabotage that does not fail them is removed or the shipped test gap is recorded in the ledger as a ruling.
- [ ] **Step 4: Path lines.** Replace each `Code: ...` line with the `Your work / Answer key` line.
- [ ] **Step 5: Verify.** The step 1 loop passes; every `exercises/...` and `code/...` path named in the nine docs exists (grep and `test -e`); the sabotage runs from step 3 are recorded.
- [ ] **Step 6: Commit** `docs: your-turn boxes and break-it-on-purpose checks`.

### Task 3: README, setup chapter, tooling doc, delivery

**Files:** Modify `README.md`, `docs/00-setup.md`, `docs/10-tooling.md`.

**Interfaces:** Consumes the presets and option from Task 1. Produces `/home/claude/learn-cpp-exercises.patch` (a `git diff 4291307 HEAD` patch) and `/home/claude/learn-cpp-with-tests.zip`.

- [ ] **Step 1: README.** Rewrite the quick start (`dev` builds chapter 00 and reports the others as waiting; `--preset solutions` shows everything green), the practice flow (write the test first, fail, pass, refactor, then run the break-it-on-purpose list, peek at `code/` last), the layout (exercises vs answer key), and the commands list. Drop the "delete the implementation" paragraph; keep a one-line optional drill note.
- [ ] **Step 2: `docs/00-setup.md`** and **`docs/10-tooling.md`**: update preset names and the sanitizer commands to use the `solutions`-based presets; mention `LCT_SOLUTIONS`.
- [ ] **Step 3: Verify from a clean clone** of this repo: `dev` (ch00 passes, exercises waiting), `solutions` (33/33), and a link check that every relative link and path in README and docs exists.
- [ ] **Step 4: Patch check.** Clone the user's GitHub repo (`https://github.com/snow4rider/learn-cpp-with-tests`) into a scratch directory, run `git apply --check` with the patch, then apply it and re-run the `dev` and `solutions` verification there. Expected: applies cleanly; both pass.
- [ ] **Step 5: Package.** Create the patch and a `git archive` zip; commit `docs: README for exercises mode`.
