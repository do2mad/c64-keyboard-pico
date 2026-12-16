# C64 Keyboard Pico – Pico 2 W firmware for the C64 Keyboard PCB by Sven Petersen
# Build: mkdir build && cd build && cmake -DPICO_SDK_PATH=... .. && make -j
cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w CACHE STRING "Board type")
include(pico_sdk_import.cmake)

project(c64_keyboard_pico C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

add_executable(c64_keyboard_pico
    main.c
    c64_scan.c
    macro.c
    pswitch.c
    ftext.c
    usb_kbd.c
    usb_out.c
    battery.c
    wire.c
    ble_link.c
    settings.c
    board.c
    ledstrip.c
    oled.c
    ui.c
    sleep.c
)

pico_generate_pio_header(c64_keyboard_pico ${CMAKE_CURRENT_LIST_DIR}/ws2812.pio)

target_include_directories(c64_keyboard_pico PRIVATE ${CMAKE_CURRENT_LIST_DIR})
target_compile_definitions(c64_keyboard_pico PRIVATE KB_BT=1)
target_compile_options(c64_keyboard_pico PRIVATE -Wall -Wextra -Wno-unused-parameter)

target_link_libraries(c64_keyboard_pico
    pico_stdlib
    tinyusb_device       # own USB descriptors (console + keyboard)
    pico_unique_id
    hardware_uart
    hardware_i2c
    hardware_pio
    hardware_pwm
    hardware_adc
    hardware_pll
    hardware_xosc
    pico_btstack_ble
    pico_btstack_cyw43
    pico_cyw43_arch_none
    pico_flash           # flash_safe_execute (ftext.c)
)

# USB serial console (115200); the descriptors come from usb_kbd.c, stdio uses its CDC port
pico_enable_stdio_usb(c64_keyboard_pico 1)
pico_enable_stdio_uart(c64_keyboard_pico 0)

pico_add_extra_outputs(c64_keyboard_pico)
