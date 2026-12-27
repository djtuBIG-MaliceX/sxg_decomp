cmake_minimum_required(VERSION 3.16)
project(sxg_native LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SXG_CORE_SOURCES
    sxg_rom.cpp
    sxg_sgp2.cpp
    sxg_sgp2_engine.cpp
    sxg_sgp2_effect.cpp
    sxg_wave_bank.cpp
    sxg_config.cpp
    sxg_smf.cpp
    sxg_sysex.cpp
    sxg_midi_state.cpp
    sxg_dsp.cpp
    sxg_engine.cpp
    sxg_voice.cpp
    sxg_voice_render.cpp
    sxg_render_pipeline.cpp
    sxg_reverb.cpp
    sxg_effect_presets.cpp
    sxg_tables.cpp
    sxg_variation.cpp
    sxg_effect_buffer.cpp
    sxg_effect_kernels.cpp
    sxg_voice_param.cpp
    sxg_effect_driver.cpp
    sxg_effect_mode2.cpp
    sxg_effect_mode2_chorus.cpp
    sxg_effect_mode2_setup.cpp
    sxg_effect_mode2_var0_large.cpp
    sxg_effect_mode2_var0_small.cpp
    sxg_effect_mode2_var123.cpp
    sxg_effect_sync.cpp
    sxg_sg_engine.cpp
    sxg_sg_core.c
    sxg_pvl_engine.cpp
    sxg_pvl_core.c
    sxg_plugin_router.cpp
)

set_source_files_properties(sxg_sg_core.c PROPERTIES LANGUAGE C)
add_library(sxg_native_core STATIC ${SXG_CORE_SOURCES})
# The mechanically translated Win9x PVL/SG cores retain 32-bit MSVC C
# idioms (implicit pointer/integer conversions, old-style prototypes and
# non-void returns without a value).  Keep them non-fatal for GCC/Clang.
target_compile_options(sxg_native_core PRIVATE
    $<$<COMPILE_LANGUAGE:C>:$<$<C_COMPILER_ID:MSVC>:/W0>>
    $<$<COMPILE_LANGUAGE:C>:$<$<NOT:$<C_COMPILER_ID:MSVC>>:-w>>
    $<$<COMPILE_LANGUAGE:C>:$<$<NOT:$<C_COMPILER_ID:MSVC>>:-fno-strict-aliasing>>
    $<$<CXX_COMPILER_ID:GNU>:-fno-strict-aliasing>
)
if(NOT MSVC)
    include(CheckCCompilerFlag)
    foreach(_sxg_flag IN ITEMS
            -Wno-error=int-conversion
            -Wno-error=incompatible-pointer-types
            -Wno-error=implicit-function-declaration
            -Wno-error=implicit-int
            -Wno-error=declaration-missing-parameter-type
            -Wno-error=return-mismatch)
        string(MAKE_C_IDENTIFIER "${_sxg_flag}" _sxg_flag_id)
        check_c_compiler_flag("${_sxg_flag}" SXG_C_${_sxg_flag_id})
        if(SXG_C_${_sxg_flag_id})
            target_compile_options(sxg_native_core PRIVATE
                $<$<COMPILE_LANGUAGE:C>:$<$<NOT:$<C_COMPILER_ID:MSVC>>:${_sxg_flag}>>
            )
        endif()
    endforeach()
endif()
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    # Keep the PVL vector kernels on SSE2 while avoiding native MMX/x87
    # register-state mixing via the custom m64 union in sxg_pvl_simd.h.
    target_compile_options(sxg_native_core PRIVATE /arch:SSE2)
endif()
set_target_properties(sxg_native_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(sxg_native_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(sxg_plugin_core STATIC sxg_plugin_core.cpp)
set_target_properties(sxg_plugin_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(sxg_plugin_core PUBLIC sxg_native_core)
target_compile_options(sxg_plugin_core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)

add_executable(sxg_native_tool sxg_native_tool.cpp)
target_link_libraries(sxg_native_tool PRIVATE sxg_native_core)
target_compile_options(sxg_native_tool PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)

find_package(ALSA QUIET)

add_executable(sxg_native_play
    sxg_native_play.cpp
    sxg_audio.cpp
    sxg_midi_in.cpp
    sxg_console_key.cpp
    sxg_wav.cpp
)
target_link_libraries(sxg_native_play PRIVATE sxg_native_core)
if(WIN32)
    target_link_libraries(sxg_native_play PRIVATE winmm)
elseif(APPLE)
    target_link_libraries(sxg_native_play PRIVATE
        "-framework AudioToolbox"
        "-framework CoreAudio"
        "-framework CoreMIDI"
    )
elseif(ALSA_FOUND)
    target_compile_definitions(sxg_native_play PRIVATE SXG_HAVE_ALSA=1)
    target_include_directories(sxg_native_play PRIVATE ${ALSA_INCLUDE_DIRS})
    target_link_libraries(sxg_native_play PRIVATE ${ALSA_LIBRARIES})
endif()
target_compile_options(sxg_native_play PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)

option(SXG_BUILD_CLAP "Build the CLAP synthesizer plugin" ON)
if(SXG_BUILD_CLAP AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../extern/clap/include/clap/clap.h")
    add_library(sxg_plugin_clap MODULE clap/sxg_clap_plugin.cpp)
    target_include_directories(sxg_plugin_clap PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../extern/clap/include
    )
    target_link_libraries(sxg_plugin_clap PRIVATE sxg_plugin_core)
    if(APPLE)
        set_target_properties(sxg_plugin_clap PROPERTIES
            BUNDLE TRUE
            BUNDLE_EXTENSION "clap"
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.syxg50.clap"
            MACOSX_BUNDLE_BUNDLE_NAME "S-YXG50"
            MACOSX_BUNDLE_BUNDLE_VERSION "1.0.0"
            MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0.0"
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/clap/Info.plist.in"
        )
    else()
        set_target_properties(sxg_plugin_clap PROPERTIES
            PREFIX ""
            SUFFIX ".clap"
        )
    endif()
    target_compile_options(sxg_plugin_clap PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W3>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
    )
endif()

option(SXG_BUILD_VST2 "Build the VST2 instrument plugin on Windows" ON)
if(SXG_BUILD_VST2 AND WIN32)
    # VST2.4: independently declared ABI header; no Steinberg SDK.
    add_library(sxg_plugin_vst2 MODULE vst2/sxg_vst2_plugin.cpp)
    target_include_directories(sxg_plugin_vst2 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/vst2
    )
    target_link_libraries(sxg_plugin_vst2 PRIVATE sxg_plugin_core)
    set_target_properties(sxg_plugin_vst2 PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
    )
    target_compile_options(sxg_plugin_vst2 PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W3>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
    )

    add_executable(sxg_vst2_probe vst2/sxg_vst2_probe.cpp)
    target_include_directories(sxg_vst2_probe PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/vst2
    )
    target_compile_options(sxg_vst2_probe PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W3>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
    )
endif()
