cmake_minimum_required(VERSION 3.16)
project(syxg50 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 64-bit macOS executables default to a 4 GiB __PAGEZERO, which leaves no
# address space below 4 GiB for the PVL/SG low-address arenas.  Intel macOS
# can shrink it at link time; Apple Silicon cannot and uses the high-address
# guest-base mode instead.
if(APPLE)
    set(SXG_MACOS_X86_64 OFF)
    if(CMAKE_OSX_ARCHITECTURES)
        if(CMAKE_OSX_ARCHITECTURES STREQUAL "x86_64")
            set(SXG_MACOS_X86_64 ON)
        endif()
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
        set(SXG_MACOS_X86_64 ON)
    endif()
    if(SXG_MACOS_X86_64)
        string(APPEND CMAKE_EXE_LINKER_FLAGS " -Wl,-pagezero_size,0x1000")
    endif()
endif()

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
    # CMake 4.1+ reports UNIX/Apple IDs such as x86_64 and i686 in addition to
    # the older MSVC x64/X86 identifiers; accept all x86 spellings.
    if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^(x64|X64|x86|X86|x86_64|AMD64|amd64|i[3-6]86|I86|IA32)$")
        set(SXG_ORIGINAL_X86_ARCH ON)
    endif()
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64|x86|X86|i[3-6]86|IA32)$")
    set(SXG_ORIGINAL_X86_ARCH ON)
endif()
if((WIN32 OR (UNIX AND NOT APPLE)) AND SXG_ORIGINAL_X86_ARCH AND NOT EMSCRIPTEN)
    add_subdirectory(original)
endif()
