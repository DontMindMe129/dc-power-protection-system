# Pure logic: no HAL, no FreeRTOS. Built for the MCU by ../../CMakeLists.txt
# and for the PC by ../../tests/CMakeLists.txt from this same file list.
add_library(fw_logic STATIC
    codes.c
    config.c
    debounce.c
    fmt.c
    measure.c
    monitor.c
    state_machine.c
    ui_menu.c
)
target_include_directories(fw_logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(fw_logic PRIVATE -Wall -Wextra)
