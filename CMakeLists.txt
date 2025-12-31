cmake_minimum_required(VERSION 3.13)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(rp2040_hid_keyboard C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(rp2040_hid_keyboard
    main.c
    usb_descriptors.c
)

target_include_directories(rp2040_hid_keyboard PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(rp2040_hid_keyboard 
    pico_stdlib
    tinyusb_device
    tinyusb_board
)

pico_add_extra_outputs(rp2040_hid_keyboard)
