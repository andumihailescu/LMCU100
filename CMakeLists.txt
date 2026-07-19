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
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(LMCU100 C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(LMCU100
    # App logic
    src/app/app.cpp
    # Lights Manager
    src/lights/lights_manager.cpp
    # CAN Manager
    src/can/can_manager.cpp
    # LMCU Command Handler
    src/lmcu/lmcu_commands.cpp
    # LMCU Commands Lookup Table
    src/lmcu/lmcu_commands_lookup_table.cpp
    # mcp2515 driver
    src/mcp2515/mcp2515.cpp
    # time
    src/time/time.cpp
    # Main executalbes
    src/main.cpp
)

# Add MCP2515 Lib
target_include_directories(LMCU100 PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/include
)

pico_set_program_name(LMCU100 "LMCU100")
pico_set_program_version(LMCU100 "1.2.0")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(LMCU100 0)
pico_enable_stdio_usb(LMCU100 0)

# Add the standard library to the build and additional pwm hardware support
target_link_libraries(LMCU100
        pico_stdlib
	hardware_pwm
	hardware_spi
)

pico_add_extra_outputs(LMCU100)

