// Copyright (c) 2026 Andrea Ballestrazzi
// SPDX-License-Identifier: MIT

#include <iostream>

#ifndef HFS_VERSION_STRING
#define HFS_VERSION_STRING "0.0.0"
#endif

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    std::cout << "HTTPFromScratch " << HFS_VERSION_STRING << '\n';
    return 0;
}
