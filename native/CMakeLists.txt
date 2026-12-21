cmake_minimum_required(VERSION 3.16)
project(sxg_native LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sxg_native_tool
    sxg_native_tool.cpp
    sxg_rom.cpp
    sxg_smf.cpp
    sxg_sysex.cpp
    sxg_midi_state.cpp
    sxg_dsp.cpp
    sxg_engine.cpp
    sxg_voice.cpp
    sxg_voice_render.cpp
    sxg_render_pipeline.cpp
    sxg_reverb.cpp
    sxg_tables.cpp
    sxg_variation.cpp
    sxg_effect_buffer.cpp
    sxg_effect_kernels.cpp
    sxg_voice_param.cpp
)
target_compile_options(sxg_native_tool PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
