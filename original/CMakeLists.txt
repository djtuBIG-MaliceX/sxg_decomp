cmake_minimum_required(VERSION 3.16)
project(sxg_original_play LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "sxg_original_play must be built as a 32-bit executable")
endif()

add_executable(sxg_original_play
    sxg_original_play.cpp
    sxg_driver.cpp
    ../native/sxg_audio.cpp
    ../native/sxg_midi_in.cpp
    ../native/sxg_console_key.cpp
    ../native/sxg_wav.cpp
    ../native/sxg_smf.cpp
    ../native/sxg_sysex.cpp
)
add_executable(sxg_vst_play
    sxg_vst_play.cpp
    ../native/sxg_audio.cpp
    ../native/sxg_midi_in.cpp
    ../native/sxg_console_key.cpp
    ../native/sxg_wav.cpp
    ../native/sxg_smf.cpp
)
if(WIN32)
    target_link_libraries(sxg_vst_play PRIVATE winmm)
endif()
target_include_directories(sxg_vst_play PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../native
)
target_compile_options(sxg_vst_play PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
target_include_directories(sxg_original_play PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../native
)
if(WIN32)
    target_link_libraries(sxg_original_play PRIVATE winmm)
endif()
target_compile_options(sxg_original_play PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
