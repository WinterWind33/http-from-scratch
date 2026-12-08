# HTTPFromScratch — agent instructions

Pure C++23 project built with CMake. No package manager: dependencies come in
through `FetchContent`.

## Layout

| Path                       | Contents                                    |
|----------------------------|---------------------------------------------|
| `src/http-from-scratch/`   | Application sources; `main.cpp` is here     |
| `tests/`                   | Catch2 v3 test suite                        |
| `scripts/`                 | Developer helper scripts                    |
| `docs/`                    | Docs of what is implemented, when there are |
| `bin/`, `lib/`             | Build outputs (git-ignored)                 |

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DHFS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Conventions

- Every CMake option, cache variable and internal variable is prefixed `HFS_`. Keep it
  that way — it is what makes the project safe to `add_subdirectory()` into something larger.
- Targets link `HTTPFromScratch::compile_options` for shared warning flags rather than calling
  `target_compile_options` directly.
- Every source file starts with the two-line header:

  ```cpp
  // Copyright (c) 2026 Andrea Ballestrazzi
  // SPDX-License-Identifier: MIT
  ```

  New `.cpp`/`.hpp` files get it too — the year is the year the file was created, not the
  current year, and existing headers are left alone.
- Formatting is fixed by `.clang-format`; run it before committing rather than reformatting by
  hand.
- `CHANGELOG.md` follows Keep a Changelog + SemVer 2.0.0. User-visible changes go under
  `## [Unreleased]`; internal churn does not.
- The single source of truth for the version is `project(VERSION ...)` in the root
  `CMakeLists.txt`, surfaced to code as `HFS_VERSION_STRING`.

## What this project is

A study project: an HTTP server and client written from scratch, to learn how HTTP works by
following the RFCs.

- **From scratch means from scratch.** Only the OS socket API (Winsock 2, POSIX sockets) and the
  C++ standard library. No HTTP, URL, TLS, crypto, JSON or networking libraries in the product.
  Catch2 in the tests is fine.
- **Agents don't write code here.** Not a line: no sources, tests, build files or scripts (if not
  for CI jobs), and no patches or ready-to-paste solutions in chat or reviews. The initial build
  scaffold was generated; everything since is written by hand. Eventually, CI files can be touched
  when requested.
- **What agents do:** review (correctness first, then C++ idioms, etc), explain
  concepts, point to the RFC section that answers a question, and help find a bug by asking and
  narrowing down, not by fixing it. Docs can be edited when he asks.
- **Docs describe what exists.** The README, `docs/`, the changelog and code comments cover only what
  is implemented. No roadmaps, plans, prototypes or brainstorming in this repository, and no
  references to private repositories or notes.
- **Learning comes first.** In reviews, you can suggest abstractions if needed, but do not overkill.
  Two rules always hold: protocol code never touches a socket, and platform `#ifdef`s stay in one place.
- **Three platforms, same pace.** Windows (MSVC), Linux (GCC and Clang, x64 and ARM) and macOS (Apple
  Clang) are equal: a feature is done when its tests pass on all three. The owner has no Mac, so macOS
  is checked only by CI. In reviews, point out code that would behave differently on one of them.
- When a feature lands, check that the README's status, the docs and `CHANGELOG.md` match it.
