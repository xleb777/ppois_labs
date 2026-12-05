cmake_minimum_required(VERSION 3.20)
project(lab1_vector_set VERSION 1.0.0 LANGUAGES CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# MSVC must read source files and emit string literals as UTF-8.
if(MSVC)
    add_compile_options(/utf-8)
endif()

option(ENABLE_COVERAGE "Собирать данные о покрытии unit-тестами" OFF)
option(BUILD_DOCS "Создать документацию Doxygen" OFF)

include(CTest)

add_library(lab1_core
    src/Vector.cpp
    src/Set.cpp
)
target_include_directories(lab1_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(lab1_core PUBLIC cxx_std_17)

add_executable(lab1_app app/main.cpp)
target_link_libraries(lab1_app PRIVATE lab1_core)

function(enable_project_warnings target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()

enable_project_warnings(lab1_core)
enable_project_warnings(lab1_app)

if(BUILD_TESTING)
    find_package(GTest 1.12 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(lab1_tests
        tests/test_main.cpp
        tests/test_vector.cpp
        tests/test_set.cpp
    )
    target_link_libraries(lab1_tests PRIVATE lab1_core GTest::gtest)
    target_include_directories(lab1_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    enable_project_warnings(lab1_tests)

    add_test(NAME lab1_unit_tests COMMAND lab1_tests)
    add_test(
        NAME lab1_cli_smoke
        COMMAND ${CMAKE_COMMAND}
            -DAPP_PATH=$<TARGET_FILE:lab1_app>
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_smoke.cmake
    )
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target_name lab1_core lab1_tests)
        if(TARGET ${target_name})
            target_compile_options(${target_name} PRIVATE --coverage -O0 -g)
            target_link_options(${target_name} PRIVATE --coverage)
        endif()
    endforeach()
    target_link_options(lab1_app PRIVATE --coverage)
endif()

if(BUILD_DOCS)
    find_program(DOXYGEN_EXECUTABLE NAMES doxygen REQUIRED)

    add_custom_target(docs
        COMMAND "${DOXYGEN_EXECUTABLE}" "Doxyfile"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Генерация документации Doxygen"
        VERBATIM
    )
endif()

install(TARGETS lab1_app RUNTIME DESTINATION bin)
set(CPACK_PACKAGE_NAME "lab1-vector-set")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Лабораторная работа №1: вектор и множества")
set(CPACK_GENERATOR "TGZ")
include(CPack)
