cmake_minimum_required(VERSION 3.16)
project(syxg50 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(native)

option(SXG_BUILD_TESTS "Build Catch2 unit tests" OFF)
if(SXG_BUILD_TESTS)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/Catch2/CMakeLists.txt")
        message(FATAL_ERROR "Catch2 submodule is missing; run: git submodule update --init --recursive")
    endif()
    set(CATCH_INSTALL_DOCS OFF CACHE BOOL "" FORCE)
    set(CATCH_INSTALL_EXTRAS OFF CACHE BOOL "" FORCE)
    add_subdirectory(extern/Catch2)
    enable_testing()
    add_subdirectory(tests)
endif()

# The original/VST hosts and their 32-bit workers map and execute x86
# Windows images, so only build them for x86/x64 targets.
set(SXG_ORIGINAL_X86_ARCH OFF)
if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID)
    if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^(x64|X64|x86|X86)$")
        set(SXG_ORIGINAL_X86_ARCH ON)
    endif()
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64|x86|X86|i[3-6]86|IA32)$")
    set(SXG_ORIGINAL_X86_ARCH ON)
endif()
if((WIN32 OR (UNIX AND NOT APPLE)) AND SXG_ORIGINAL_X86_ARCH)
    add_subdirectory(original)
endif()
