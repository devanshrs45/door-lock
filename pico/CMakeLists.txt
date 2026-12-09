# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(guestlock C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(guestlock
    tests/stage1_demo.c
    src/board/neopixel.c
    src/board/buttons.c
    src/core/feedback.c
)
pico_generate_pio_header(guestlock ${CMAKE_CURRENT_LIST_DIR}/src/board/ws2812.pio)
target_include_directories(guestlock PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)

pico_set_program_name(guestlock "guestlock")
pico_set_program_version(guestlock "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(guestlock 0)
pico_enable_stdio_usb(guestlock 1)

# Add the standard library to the build
target_link_libraries(guestlock
        pico_stdlib
        hardware_pio)

# Add the standard include files to the build
target_include_directories(guestlock PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(guestlock)

