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
