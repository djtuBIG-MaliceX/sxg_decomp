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

if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_subdirectory(original)
endif()
