cmake_minimum_required(VERSION 3.16)
project(sports_club_lab2 VERSION 1.0.0 LANGUAGES CXX)

# Keep Windows release archives independent from an installed MSVC runtime.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

option(ENABLE_COVERAGE "Enable GCC coverage instrumentation" OFF)
option(BUILD_TESTING "Build unit tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sports_club_lib src/club.cpp)
target_include_directories(sports_club_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(MSVC)
    target_compile_options(sports_club_lib PRIVATE /W4 /utf-8)
else()
    target_compile_options(sports_club_lib PRIVATE -Wall -Wextra -Wpedantic -Wno-missing-field-initializers)
endif()

add_executable(sports_club app/main.cpp)
target_link_libraries(sports_club PRIVATE sports_club_lib)
if(MSVC)
    target_compile_options(sports_club PRIVATE /W4 /utf-8)
else()
    target_compile_options(sports_club PRIVATE -Wall -Wextra -Wpedantic -Wno-missing-field-initializers)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(sports_club_lib PRIVATE --coverage -O0 -g)
    target_link_options(sports_club_lib PRIVATE --coverage)
    target_compile_options(sports_club PRIVATE --coverage -O0 -g)
    target_link_options(sports_club PRIVATE --coverage)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_executable(sports_club_tests tests/test_main.cpp)
    target_link_libraries(sports_club_tests PRIVATE sports_club_lib)
    if(MSVC)
        target_compile_options(sports_club_tests PRIVATE /W4 /utf-8)
    else()
        target_compile_options(sports_club_tests PRIVATE -Wall -Wextra -Wpedantic -Wno-missing-field-initializers)
    endif()
    if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(sports_club_tests PRIVATE --coverage -O0 -g)
        target_link_options(sports_club_tests PRIVATE --coverage)
    endif()
    add_test(NAME sports_club_unit_tests COMMAND sports_club_tests)
endif()

install(TARGETS sports_club RUNTIME DESTINATION bin)

if(ENABLE_COVERAGE)
    find_program(GCOVR_EXECUTABLE gcovr)
    if(GCOVR_EXECUTABLE)
        add_custom_target(coverage
            COMMAND ${GCOVR_EXECUTABLE}
                --root ${CMAKE_CURRENT_SOURCE_DIR}
                --filter "${CMAKE_CURRENT_SOURCE_DIR}/include/.*"
                --filter "${CMAKE_CURRENT_SOURCE_DIR}/src/.*"
                --exclude "${CMAKE_CURRENT_SOURCE_DIR}/tests/.*"
                --exclude "${CMAKE_CURRENT_SOURCE_DIR}/app/.*"
                --print-summary
                --fail-under-line 90
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            DEPENDS sports_club_tests
            COMMENT "Checking line coverage (minimum 90%)"
            VERBATIM
        )
    endif()
endif()
