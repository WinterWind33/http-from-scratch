# Copyright (c) 2026 Andrea Ballestrazzi
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.24)

project(HTTPFromScratch
    VERSION 0.1.0
    DESCRIPTION "An HTTP server and client written from scratch on raw sockets, growing as I study networking, cryptography and security."
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# Options and cache variables (all prefixed with HFS_)
# ---------------------------------------------------------------------------
set(HFS_CXX_STANDARD 23 CACHE STRING "C++ standard used to build HTTPFromScratch")
set_property(CACHE HFS_CXX_STANDARD PROPERTY STRINGS 17 20 23 26)

option(HFS_BUILD_TESTS "Build the HTTPFromScratch test suite" ${PROJECT_IS_TOP_LEVEL})
option(HFS_BUILD_EXAMPLES "Build the examples" OFF)
option(HFS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# ---------------------------------------------------------------------------
# Language configuration
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD ${HFS_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# ---------------------------------------------------------------------------
# Versioning
# ---------------------------------------------------------------------------
set(HFS_VERSION ${PROJECT_VERSION})
set(HFS_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(HFS_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(HFS_VERSION_PATCH ${PROJECT_VERSION_PATCH})

# ---------------------------------------------------------------------------
# Output directories: <root>/bin for executables, <root>/lib for libraries
# ---------------------------------------------------------------------------
set(HFS_BIN_DIR "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Runtime output directory")
set(HFS_LIB_DIR "${CMAKE_SOURCE_DIR}/lib" CACHE PATH "Library and archive output directory")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${HFS_BIN_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${HFS_LIB_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${HFS_LIB_DIR}")

# Multi-config generators (Visual Studio, Ninja Multi-Config) otherwise append
# a per-configuration subdirectory; pin each configuration to the same place.
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
  string(TOUPPER "${config}" config_upper)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_upper} "${HFS_BIN_DIR}")
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${config_upper} "${HFS_LIB_DIR}")
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${config_upper} "${HFS_LIB_DIR}")
endforeach()

# ---------------------------------------------------------------------------
# Shared compile settings, consumed via target_link_libraries(<t> PRIVATE ...)
# ---------------------------------------------------------------------------
add_library(HFS_compile_options INTERFACE)
add_library(HTTPFromScratch::compile_options ALIAS HFS_compile_options)

if(MSVC)
  target_compile_options(HFS_compile_options INTERFACE /W4 /permissive- /utf-8)

  if(HFS_WARNINGS_AS_ERRORS)
    target_compile_options(HFS_compile_options INTERFACE /WX)
  endif()
else()
  target_compile_options(HFS_compile_options INTERFACE -Wall -Wextra -Wpedantic)

  if(HFS_WARNINGS_AS_ERRORS)
    target_compile_options(HFS_compile_options INTERFACE -Werror)
  endif()
endif()

# ---------------------------------------------------------------------------
# Subdirectories
# ---------------------------------------------------------------------------
add_subdirectory(src/http-from-scratch)

if(HFS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(HFS_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

message(STATUS "HTTPFromScratch ${HFS_VERSION} | C++${HFS_CXX_STANDARD} | tests: ${HFS_BUILD_TESTS}")
