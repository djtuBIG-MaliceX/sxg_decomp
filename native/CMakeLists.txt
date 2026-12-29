cmake_minimum_required(VERSION 3.16)
project(sxg_native LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT MSVC)
    # The mechanically translated x86 cores assume plain char is signed.
    add_compile_options(-fsigned-char)
endif()

if(EMSCRIPTEN)
    # Emscripten's wasm32 target keeps the portable engines intact. The
    # exceptions flag is required by the original source; the stack/memory
    # settings accommodate the embedded AWM/SGP2 decoding and DSP buffers.
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-fexceptions>)
    add_link_options(
        -fexceptions
        -sSTACK_SIZE=8388608
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=67108864
        -sEMULATE_FUNCTION_POINTER_CASTS=1
        # Binaryen 6.0's fpcast-emu pass crashes/misvalidates at -O2/-O3 on
        # the PVL/SG function-pointer casts; -O1 links cleanly.
        -O1
    )
endif()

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
    sxg_voice_render_chunk.cpp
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
    sxg_pvl_core_scalar.c
    sxg_plugin_router.cpp
    sxg_guest_ptr.cpp
)

# Generate the symbol prefix map for the scalar PVL core fallback.
set(SXG_PVL_SCALAR_PREFIX "${CMAKE_CURRENT_BINARY_DIR}/sxg_pvl_scalar_prefix.h")
file(WRITE "${SXG_PVL_SCALAR_PREFIX}" "/* Generated scalar PVL symbol prefixes. */\n")
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/sxg_pvl_core.c" _sxg_pvl_decl_lines
     REGEX "^[A-Za-z_].*\\(")
foreach(_sxg_line IN LISTS _sxg_pvl_decl_lines)
    if(NOT _sxg_line MATCHES "^typedef" AND
       _sxg_line MATCHES "^[A-Za-z_][A-Za-z0-9_ *]*[ \t]+([A-Za-z_][A-Za-z0-9_]*)[ \t]*\\(")
        set(_sxg_name "${CMAKE_MATCH_1}")
        if(NOT _sxg_name STREQUAL "pvl_low_function_thunk" AND
           NOT _sxg_name MATCHES "^(int|char|void|unsigned|signed|short|long|float|double|struct|const|static)$")
            file(APPEND "${SXG_PVL_SCALAR_PREFIX}"
                 "#define ${_sxg_name} pvl_scalar_${_sxg_name}\n")
        endif()
    endif()
endforeach()
set_source_files_properties(sxg_pvl_core_scalar.c PROPERTIES
    INCLUDE_DIRECTORIES "${CMAKE_CURRENT_BINARY_DIR}")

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
    check_c_compiler_flag("-ffp-contract=off" SXG_C_FP_CONTRACT_OFF)
    if(SXG_C_FP_CONTRACT_OFF)
        target_compile_options(sxg_native_core PRIVATE
            $<$<COMPILE_LANGUAGE:C>:-ffp-contract=off>
            $<$<COMPILE_LANGUAGE:CXX>:-ffp-contract=off>
        )
    endif()
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
        target_compile_options(sxg_native_core PRIVATE -march=x86-64)
    endif()
endif()
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    # Keep the PVL vector kernel on SSE2 while avoiding native MMX/x87
    # register-state mixing via the custom m64 union in sxg_pvl_simd.h; the
    # scalar fallback is compiled for baseline IA32.
    set_source_files_properties(sxg_pvl_core.c PROPERTIES COMPILE_OPTIONS "/arch:SSE2")
    set_source_files_properties(sxg_pvl_core_scalar.c PROPERTIES COMPILE_OPTIONS "/arch:IA32")
endif()
set_target_properties(sxg_native_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(sxg_native_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../extern/simde/simde/x86/sse2.h")
    message(FATAL_ERROR "SIMDe submodule missing; run: git submodule update --init --recursive")
endif()
target_include_directories(sxg_native_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../extern/simde"
)

add_library(sxg_plugin_core STATIC sxg_plugin_core.cpp)
set_target_properties(sxg_plugin_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(sxg_plugin_core PUBLIC sxg_native_core)
target_compile_options(sxg_plugin_core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)

add_executable(sxg_native_tool sxg_native_tool.cpp)
target_link_libraries(sxg_native_tool PRIVATE sxg_native_core)
if(EMSCRIPTEN)
    target_link_options(sxg_native_tool PRIVATE -sNODERAWFS=1)
endif()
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
if(EMSCRIPTEN)
    # The Node/Browser CLI build uses Node's raw filesystem for --offline
    # table lookup; the browser page uses sxg_native_wasm's memory ABI.
    target_link_options(sxg_native_play PRIVATE -sNODERAWFS=1)
endif()
if(WIN32)
    target_link_libraries(sxg_native_play PRIVATE winmm)
elseif(APPLE)
    target_link_libraries(sxg_native_play PRIVATE
        "-framework AudioToolbox"
        "-framework CoreAudio"
        "-framework CoreFoundation"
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
if(EMSCRIPTEN)
    set(SXG_BUILD_CLAP OFF CACHE BOOL "CLAP plugin is not built in the wasm browser target" FORCE)
endif()
if(SXG_BUILD_CLAP AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../extern/clap/include/clap/clap.h")
    add_library(sxg_plugin_clap MODULE clap/sxg_clap_plugin.cpp)
    target_include_directories(sxg_plugin_clap PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../extern/clap/include
    )
    target_link_libraries(sxg_plugin_clap PRIVATE sxg_plugin_core)
    set_target_properties(sxg_plugin_clap PROPERTIES
        OUTPUT_NAME "SXG-Native"
        # Keep MSVC's import library/export file out of the Release directory so
        # the CLAP and VST2 targets do not race on the same SXG-Native.lib/exp.
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/plugin_clap_lib"
    )
    if(APPLE)
        set_target_properties(sxg_plugin_clap PROPERTIES
            BUNDLE TRUE
            BUNDLE_EXTENSION "clap"
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.syxg50.clap"
            MACOSX_BUNDLE_BUNDLE_NAME "SXG Native"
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
        OUTPUT_NAME "SXG-Native"
        PREFIX ""
        SUFFIX ".dll"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/plugin_vst2_lib"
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

if(EMSCRIPTEN)
    add_executable(sxg_native_wasm sxg_wasm.cpp)
    target_link_libraries(sxg_native_wasm PRIVATE sxg_native_core)
    target_compile_options(sxg_native_wasm PRIVATE
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-O2 -Wall -Wextra>
    )
    target_link_options(sxg_native_wasm PRIVATE
        -fexceptions
        -sSTACK_SIZE=8388608
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=67108864
        -sEMULATE_FUNCTION_POINTER_CASTS=1
        -sMODULARIZE=1
        -sEXPORT_NAME=createSxgModule
        -sFILESYSTEM=0
        -sENVIRONMENT=web,node,worker
        -sEXPORTED_FUNCTIONS=_malloc,_free,_sxg_wasm_last_error,_sxg_wasm_create,_sxg_wasm_create_with_options,_sxg_wasm_create_with_config,_sxg_wasm_create_adopt_with_config,_sxg_wasm_dispose,_sxg_wasm_midi_duration,_sxg_wasm_render,_sxg_wasm_is_sgp2,_sxg_wasm_plugin_status,_sxg_wasm_live_start,_sxg_wasm_live_midi,_sxg_wasm_live_render,_sxg_wasm_live_stop
        -sEXPORTED_RUNTIME_METHODS=ccall,cwrap,HEAPU8,HEAPU16,HEAPU32,HEAP32,getValue,setValue
    )
    set_target_properties(sxg_native_wasm PROPERTIES
        OUTPUT_NAME "sxg_native_wasm"
        SUFFIX ".js"
    )
endif()
