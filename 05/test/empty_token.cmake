execute_process(COMMAND "${PROGRAM}" "" RESULT_VARIABLE code
    OUTPUT_VARIABLE out ERROR_VARIABLE err)
file(READ "${DATA_DIR}/empty_token.expected" expected_out)
file(READ "${DATA_DIR}/empty_token.expected_err" expected_err)
string(REPLACE "\r\n" "\n" out "${out}")
string(REPLACE "\r\n" "\n" err "${err}")
if(NOT "${code}" STREQUAL "1" OR NOT "${out}" STREQUAL "${expected_out}" OR NOT "${err}" STREQUAL "${expected_err}")
    message(FATAL_ERROR "Empty argument: unexpected exit code, stdout or stderr")
endif()
