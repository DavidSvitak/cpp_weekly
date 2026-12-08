add_executable(walk_unit_tests unit/test_walk.cpp)
target_link_libraries(walk_unit_tests PRIVATE
    walk_lib Catch2::Catch2WithMain cpp_weekly_warnings)
catch_discover_tests(walk_unit_tests
    TEST_PREFIX "04." PROPERTIES LABELS "unit")

set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
# Extract exercise04-data.zip into 04/test/ before configuring.
# Fixtures are supplied directly; no generation script is needed.
function(walk_case name code)
    if(NOT EXISTS "${DATA_DIR}/${name}.expected")
        message(FATAL_ERROR "Missing fixture: ${DATA_DIR}/${name}.expected. Extract exercise04-data.zip into 04/test/.")
    endif()
    if(NOT code EQUAL 0)
        if(NOT EXISTS "${DATA_DIR}/${name}.expected_err")
            message(FATAL_ERROR "Missing fixture: ${DATA_DIR}/${name}.expected_err. Extract exercise04-data.zip into 04/test/.")
        endif()
        set(stderr_check EXPECTED_STDERR "${DATA_DIR}/${name}.expected_err")
    else()
        set(stderr_check NO_STDERR)
    endif()
    add_cli_test(
        NAME 04.e2e.${name}
        PROGRAM walk_distribution
        ARGS ${ARGN}
        WORKING_DIRECTORY "${DATA_DIR}"
        EXPECTED_STDOUT "${DATA_DIR}/${name}.expected"
        ${stderr_check}
        EXPECTED_EXIT_CODE ${code})
endfunction()

walk_case(normal       0 5 2 4)
walk_case(one_step     0 5 2 1)
walk_case(zero_steps   0 5 3 0)
walk_case(left        0 5 0 10)
walk_case(right       0 5 4 10)
walk_case(two_sites   0 2 1 10000)
walk_case(asymmetric  0 4 1 3)
walk_case(long_run    0 3 1 10000)
walk_case(leading_zero 0 005 002 004)

walk_case(no_args     1)
walk_case(too_few     1 5 2)
walk_case(extra       1 5 2 4 extra)
walk_case(text        1 five 2 4)
walk_case(suffix      1 5 2x 4)
walk_case(decimal     1 5 2 4.0)
walk_case(negative    1 5 -1 4)
walk_case(plus        1 +5 2 4)
walk_case(whitespace  1 " 5" 2 4)
walk_case(overflow    1 5 2 9999999999999999999999999999999999999999)
walk_case(zero_sites  1 0 0 0)
walk_case(one_site    1 1 0 0)
walk_case(too_wide    1 102 0 0)
walk_case(bad_start   1 5 5 4)
walk_case(too_long    1 5 2 10001)
