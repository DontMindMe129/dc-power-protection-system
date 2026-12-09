# Host (PC) unit tests for src/logic. Separate project: uses the PC's gcc,
# not the ARM toolchain.
#   cmake -S tests -B tests/build -G Ninja
#   cmake --build tests/build && ctest --test-dir tests/build --output-on-failure
cmake_minimum_required(VERSION 3.22)
project(fw_logic_tests C)
set(CMAKE_C_STANDARD 11)

add_subdirectory(../src/logic logic)

enable_testing()
foreach(name test_config test_state_machine test_fmt test_ui_menu test_monitor test_measure test_debounce)
    add_executable(${name} ${name}.c)
    target_link_libraries(${name} fw_logic)
    target_compile_options(${name} PRIVATE -Wall -Wextra)
    add_test(NAME ${name} COMMAND ${name})
endforeach()
