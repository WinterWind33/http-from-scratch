# Copyright (c) 2026 Andrea Ballestrazzi
# SPDX-License-Identifier: MIT

include(FetchContent)

FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.16.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(http-from-scratch_tests)

target_sources(http-from-scratch_tests
    PRIVATE
  test_placeholder.cpp
)

target_link_libraries(http-from-scratch_tests
    PRIVATE
  HTTPFromScratch::compile_options
  Catch2::Catch2WithMain
)

catch_discover_tests(http-from-scratch_tests)
