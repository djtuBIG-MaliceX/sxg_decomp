add_executable(sxg_tests config_test.cpp)
target_link_libraries(sxg_tests PRIVATE sxg_native_core Catch2::Catch2WithMain)
target_compile_definitions(sxg_tests PRIVATE
    SXG_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)
target_compile_options(sxg_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
add_test(NAME sxg_tests COMMAND sxg_tests)

add_executable(sxg_sgp2_tests sgp2_test.cpp)
target_link_libraries(sxg_sgp2_tests PRIVATE sxg_native_core Catch2::Catch2WithMain)
target_compile_definitions(sxg_sgp2_tests PRIVATE
    SXG_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)
target_compile_options(sxg_sgp2_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
add_test(NAME sxg_sgp2_tests COMMAND sxg_sgp2_tests)

add_executable(sxg_effect_tests effect_test.cpp)
target_link_libraries(sxg_effect_tests PRIVATE sxg_native_core Catch2::Catch2WithMain)
target_compile_definitions(sxg_effect_tests PRIVATE
    SXG_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)
target_compile_options(sxg_effect_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
add_test(NAME sxg_effect_tests COMMAND sxg_effect_tests)

add_executable(sxg_engine_alloc_tests engine_alloc_test.cpp)
target_link_libraries(sxg_engine_alloc_tests PRIVATE sxg_native_core Catch2::Catch2WithMain)
target_compile_definitions(sxg_engine_alloc_tests PRIVATE
    SXG_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)
target_compile_options(sxg_engine_alloc_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
add_test(NAME sxg_engine_alloc_tests COMMAND sxg_engine_alloc_tests)

add_executable(sxg_plugin_tests plugin_test.cpp)
target_link_libraries(sxg_plugin_tests PRIVATE sxg_native_core Catch2::Catch2WithMain)
target_compile_definitions(sxg_plugin_tests PRIVATE
    SXG_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
)
target_compile_options(sxg_plugin_tests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W3>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -O2>
)
add_test(NAME sxg_plugin_tests COMMAND sxg_plugin_tests)
