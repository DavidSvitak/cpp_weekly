# ---- Unit tests ----

add_executable(task_unit_tests
    unit/test_load_tasks.cpp
    unit/test_parse_task.cpp
    unit/test_rank_tasks.cpp
)

target_link_libraries(task_unit_tests PRIVATE
    task_lib
    Catch2::Catch2WithMain
    cpp_weekly_warnings
)

catch_discover_tests(task_unit_tests
    TEST_PREFIX "03."
    PROPERTIES LABELS "unit"
)

# ---- End-to-end tests ----

set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")

file(GLOB task_cases CONFIGURE_DEPENDS "${DATA_DIR}/*.tasks")

foreach(task_file IN LISTS task_cases)
    cmake_path(GET task_file STEM name)

    if(EXISTS "${DATA_DIR}/${name}.expected_err")
        set(stderr_check
            EXPECTED_STDERR "${DATA_DIR}/${name}.expected_err"
        )
    else()
        set(stderr_check NO_STDERR)
    endif()

    add_cli_test(
        NAME 03.e2e.${name}
        PROGRAM task_rank
        ARGS ${name}.tasks
        WORKING_DIRECTORY "${DATA_DIR}"
        EXPECTED_STDOUT "${DATA_DIR}/${name}.expected"
        ${stderr_check}
    )
endforeach()

add_cli_test(
    NAME 03.e2e.no_arguments_fails
    PROGRAM task_rank
    WORKING_DIRECTORY "${DATA_DIR}"
    EXPECTED_STDOUT "${DATA_DIR}/empty.expected"
    EXPECTED_STDERR "${DATA_DIR}/usage.expected_err"
    EXPECTED_EXIT_CODE 1
)

add_cli_test(
    NAME 03.e2e.too_many_arguments_fails
    PROGRAM task_rank
    ARGS normal.tasks extra.tasks
    WORKING_DIRECTORY "${DATA_DIR}"
    EXPECTED_STDOUT "${DATA_DIR}/empty.expected"
    EXPECTED_STDERR "${DATA_DIR}/usage.expected_err"
    EXPECTED_EXIT_CODE 1
)

add_cli_test(
    NAME 03.e2e.missing_file_fails
    PROGRAM task_rank
    ARGS does_not_exist.tasks
    WORKING_DIRECTORY "${DATA_DIR}"
    EXPECTED_STDOUT "${DATA_DIR}/empty.expected"
    EXPECTED_STDERR "${DATA_DIR}/missing_file.expected_err"
    EXPECTED_EXIT_CODE 1
)