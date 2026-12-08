# Copyright (c) 2026 Andrea Ballestrazzi
# SPDX-License-Identifier: MIT

add_executable(http-from-scratch)

target_sources(http-from-scratch
    PRIVATE
  main.cpp
)

target_include_directories(http-from-scratch
    PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(http-from-scratch
    PRIVATE
  HFS_VERSION_STRING="${HFS_VERSION}"
)

target_link_libraries(http-from-scratch
    PRIVATE
  HTTPFromScratch::compile_options
)
