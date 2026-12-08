# HTTP From Scratch

An HTTP server and client written from scratch on raw sockets (Winsock on Windows, POSIX on Linux
and macOS), in C++23. No HTTP library, no networking framework: only the operating
system's sockets.

It's a study project, written to learn how HTTP works by following the RFCs.

**Written by hand.** Everything is written without AI agents, which only review, explain and help
with the docs.

## Disclaimer

**Not for production.** This is code written to learn.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DHFS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
```
