cmake_minimum_required(VERSION 3.16)
project(syxg50 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(native)
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_subdirectory(original)
endif()
