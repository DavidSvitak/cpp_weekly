add_executable(sample_buffer_unit_tests unit/test_sample_buffer.cpp)
target_link_libraries(sample_buffer_unit_tests PRIVATE sample_buffer_lib Catch2::Catch2WithMain cpp_weekly_warnings)
catch_discover_tests(sample_buffer_unit_tests TEST_PREFIX "06." PROPERTIES LABELS "unit")
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
function(buffer_case name code)
    set(check NO_STDERR)
    if(NOT code EQUAL 0)
        set(check EXPECTED_STDERR "${DATA_DIR}/${name}.expected_err")
    endif()
    add_cli_test(NAME "06.e2e.${name}" PROGRAM buffer_demo ARGS ${ARGN}
        WORKING_DIRECTORY "${DATA_DIR}"
        EXPECTED_STDOUT "${DATA_DIR}/${name}.expected" ${check} EXPECTED_EXIT_CODE ${code})
endfunction()
buffer_case(clone 0 "clone")
buffer_case(move 0 "move")
buffer_case(empty 0 "empty")
buffer_case(bounds 0 "bounds")
buffer_case(unknown 1 "unknown")
buffer_case(case 1 "Clone")
buffer_case(space 1 " clone")
buffer_case(none 1 )
buffer_case(extra 1 "clone" "extra")
# Preserve an actual empty argument, which the shared helper's list expansion drops.
add_test(NAME 06.e2e.empty_token COMMAND ${CMAKE_COMMAND}
    "-DPROGRAM=$<TARGET_FILE:buffer_demo>" "-DDATA_DIR=${DATA_DIR}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/empty_token.cmake")
set_tests_properties(06.e2e.empty_token PROPERTIES LABELS "e2e")
