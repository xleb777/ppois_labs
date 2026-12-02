if(NOT DEFINED APP_PATH OR NOT EXISTS "${APP_PATH}")
    message(FATAL_ERROR "Application executable was not found: ${APP_PATH}")
endif()

set(input_file "${CMAKE_CURRENT_BINARY_DIR}/cli_smoke_input.txt")
file(WRITE "${input_file}"
    "1\n"
    "0 0 0 1 0 0\n"
    "0 0 0 0 1 0\n"
    "2\n2\n"
    "2\n2\n"
    "1\n{1, 2, 3, {4, 5}, {}}\n"
    "2\n{2, 3}\n"
    "7\n{4, 5}\n"
    "8\n{6, 7}\n"
    "9\n{6, 7}\n"
    "4\n5\n6\n10\n0\n"
    "3\n"
    "1\n{{1, 2}, {3}, {}}\n"
    "3\n10\n0\n"
    "0\n"
)
execute_process(
    COMMAND "${APP_PATH}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE app_output
    ERROR_VARIABLE app_error
    RESULT_VARIABLE app_result
    TIMEOUT 10
)
file(REMOVE "${input_file}")

if(NOT app_result EQUAL 0)
    message(FATAL_ERROR "CLI exited with code ${app_result}: ${app_error}")
endif()

# On Windows, execute_process captures the program's UTF-8 output through a
# pipe. CMake may decode captured Cyrillic differently from the terminal's
# code page, so this smoke test deliberately checks ASCII-only output tokens.
# Russian UI text is still visible when the application is run interactively.
foreach(expected_text IN ITEMS
    "1. "
    "2. "
    "3. "
    "A + B ="
    "A * B ="
    "P(A) ="
    "{{1, 2}, {3}, {}}"
)
    string(FIND "${app_output}" "${expected_text}" found_position)
    if(found_position EQUAL -1)
        message(FATAL_ERROR "Expected CLI output token was not found: ${expected_text}")
    endif()
endforeach()
