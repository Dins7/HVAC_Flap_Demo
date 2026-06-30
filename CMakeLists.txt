cmake_minimum_required(VERSION 3.16)

project(hvac_flap_controller C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(hvac_flap_controller
    src/hvac_flap_controller.c
    src/hvac_flap_positions.c
    src/hvac_flap_simulation.c
    src/hvac_flap_log.c
)

target_include_directories(hvac_flap_controller
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

function(enable_project_warnings target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

enable_project_warnings(hvac_flap_controller)

add_executable(hvac_flap_demo src/main.c)
target_link_libraries(hvac_flap_demo PRIVATE hvac_flap_controller)
enable_project_warnings(hvac_flap_demo)

add_executable(test_hvac_flap_controller tests/test_hvac_flap_controller.c)
target_link_libraries(test_hvac_flap_controller PRIVATE hvac_flap_controller)
enable_project_warnings(test_hvac_flap_controller)

enable_testing()
add_test(NAME hvac_flap_controller_unit COMMAND test_hvac_flap_controller)
set_tests_properties(hvac_flap_controller_unit PROPERTIES LABELS "unit;poc")

add_test(NAME hvac_flap_quickstart COMMAND hvac_flap_demo)
set_tests_properties(hvac_flap_quickstart PROPERTIES LABELS "quickstart;poc")
