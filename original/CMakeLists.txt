cmake_minimum_required(VERSION 3.16)
project(sxg_original_play LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(ALSA QUIET)

set(SXG_AUDIO_SOURCES
    ../native/sxg_audio.cpp
    ../native/sxg_midi_in.cpp
    ../native/sxg_console_key.cpp
    ../native/sxg_wav.cpp
    ../native/sxg_smf.cpp
    ../native/sxg_sysex.cpp
    ../native/sxg_config.cpp
)

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(SXG_DIRECT_HOST ON)
else()
    set(SXG_DIRECT_HOST OFF)
endif()

if(SXG_DIRECT_HOST)
    add_executable(sxg_original_play
        sxg_original_play.cpp
        sxg_driver.cpp
        sxg_engine.cpp
        ${SXG_AUDIO_SOURCES}
    )
    target_compile_definitions(sxg_original_play PRIVATE SXG_DIRECT_ORIGINAL=1)
    if(WIN32)
        target_sources(sxg_original_play PRIVATE
            sxg_le_image.cpp
            sxg_vxd_driver.cpp
            sxg_pvl_engine.cpp
            sxg_sg_engine.cpp
            sxg_plugin_engine.cpp
        )
    endif()


    add_executable(sxg_vst_play
        sxg_vst_play.cpp
        ${SXG_AUDIO_SOURCES}
    )
    target_compile_definitions(sxg_vst_play PRIVATE SXG_DIRECT_VST=1)

    add_executable(sxg_original_worker
        sxg_original_play.cpp
        sxg_driver.cpp
        sxg_engine.cpp
        ${SXG_AUDIO_SOURCES}
    )
    target_compile_definitions(sxg_original_worker PRIVATE
        SXG_DIRECT_ORIGINAL=1
        SXG_WORKER_ONLY=1
    )
    if(WIN32)
        target_sources(sxg_original_worker PRIVATE
            sxg_le_image.cpp
            sxg_vxd_driver.cpp
            sxg_pvl_engine.cpp
            sxg_sg_engine.cpp
            sxg_plugin_engine.cpp
        )
    endif()

    add_executable(sxg_vst_worker
        sxg_vst_play.cpp
        ${SXG_AUDIO_SOURCES}
    )
    target_compile_definitions(sxg_vst_worker PRIVATE
        SXG_DIRECT_VST=1
        SXG_WORKER_ONLY=1
    )
    set(SXG_PLAYER_TARGETS sxg_original_play sxg_vst_play sxg_original_worker sxg_vst_worker)
else()
    add_executable(sxg_original_play
        sxg_original_play.cpp
        sxg_worker_client.cpp
        ${SXG_AUDIO_SOURCES}
    )
    add_executable(sxg_vst_play
        sxg_vst_play.cpp
        sxg_worker_client.cpp
        ${SXG_AUDIO_SOURCES}
    )
    set(SXG_PLAYER_TARGETS sxg_original_play sxg_vst_play)
endif()

foreach(target IN LISTS SXG_PLAYER_TARGETS)
    target_include_directories(${target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../native
    )
    if(SXG_DIRECT_HOST AND NOT WIN32)
        target_sources(${target} PRIVATE sxg_linux_pe.cpp)
    endif()
    if(WIN32)
        target_link_libraries(${target} PRIVATE winmm)
    elseif(ALSA_FOUND)
        target_compile_definitions(${target} PRIVATE SXG_HAVE_ALSA=1)
        target_include_directories(${target} PRIVATE ${ALSA_INCLUDE_DIRS})
        target_link_libraries(${target} PRIVATE ${ALSA_LIBRARIES})
    endif()
    target_compile_options(${target} PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W3>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
    )
endforeach()
