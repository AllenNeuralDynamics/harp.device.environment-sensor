cmake_minimum_required(VERSION 3.13)
find_package(Git REQUIRED)
execute_process(COMMAND "${GIT_EXECUTABLE}" rev-parse --short HEAD OUTPUT_VARIABLE COMMIT_ID OUTPUT_STRIP_TRAILING_WHITESPACE)
message(STATUS "Computed Git Hash: ${COMMIT_ID}")
add_definitions(-DGIT_HASH="${COMMIT_ID}") # Usable in source code.
# Generate device.yml interface hash
file(SHA1 "${CMAKE_CURRENT_SOURCE_DIR}/../device.yml" INTERFACE_HASH_STR)
set(BYTE_ARRAY "")
string(LENGTH "${INTERFACE_HASH_STR}" HEX_LEN)
math(EXPR LOOP_MAX "${HEX_LEN} - 1")
foreach(I RANGE 0 ${LOOP_MAX} 2)
    string(SUBSTRING "${INTERFACE_HASH_STR}" ${I} 2 HEX_BYTE)
    list(APPEND BYTE_ARRAY "0x${HEX_BYTE}")
endforeach()
string(JOIN ", " INTERFACE_HASH ${BYTE_ARRAY})
message(STATUS "Device Interface SHA-1 Hash: ${INTERFACE_HASH_STR}")

# Specify USB Manufacturer and Product descriptions.
add_definitions(-DUSBD_MANUFACTURER="Allen Institute")
add_definitions(-DUSBD_PRODUCT="Environment Sensor")


if (DEFINED PICO_SDK_PATH)
    message("Using explicitly defined PICO_SDK_PATH.")
elseif (DEFINED ENV{PICO_SDK_PATH} AND NOT DEFINED PICO_SDK_PATH)
    add_definitions(-DPICO_SDK_PATH="$ENV{PICO_SDK_PATH}")
    message("Using environment variable PICO_SDK_PATH.")
else()
    message(SEND_ERROR "PICO_SDK_PATH is not defined either as an environment "
"variable or explicitly via 'cmake -DPICO_SDK_PATH=<path to pico sdk> ..'")
endif()
include(${PICO_SDK_PATH}/pico_sdk_init.cmake)


project(env_sensor)

set(CMAKE_CXX_STANDARD 23)

# Enable try/catch exception interface.
#set(PICO_CXX_ENABLE_EXCEPTIONS 1)


# initialize the Raspberry Pi Pico SDK
pico_sdk_init()

# Add Harp Core as separate library.
add_subdirectory(lib/core.pico/firmware lib_build/core.pico)

if(NOT DEBUG)
    add_executable(${PROJECT_NAME}
        src/main.cpp
    )
else()
    add_executable(${PROJECT_NAME}
    src/main_debug_noharp.cpp
    )
endif()

add_library(bme68x
    src/bme68x.c
)
add_library(Adafruit_BME680_rpi
    src/Adafruit_BME680_rpi.cpp
)
add_library(myspi
    src/myspi.cpp
)
add_library(core1_sensor
    src/core1_sensor.cpp
)
add_library(arduino
    src/Arduino.cpp
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    "INTERFACE_HASH={${INTERFACE_HASH}}"
)

##############

# Specify where to look for header files if they're not all in the same place.
#target_include_directories(${PROJECT_NAME} PUBLIC inc)
# Specify where to look for header files if they're all in one place.
include_directories(inc)

# Link libraries to the targets that need them.
target_link_libraries(arduino pico_stdlib)
target_link_libraries(myspi hardware_spi pico_stdlib)
target_link_libraries(Adafruit_BME680_rpi pico_stdlib bme68x myspi arduino)

if(NOT DEBUG)
    target_link_libraries(core1_sensor Adafruit_BME680_rpi harp_core)
    target_link_libraries(${PROJECT_NAME} pico_stdlib pico_multicore harp_core harp_sync harp_c_app core1_sensor)
else() 
    target_link_libraries(${PROJECT_NAME} Adafruit_BME680)
endif()


# create map/bin/hex/uf2 file in addition to ELF.
pico_add_extra_outputs(${PROJECT_NAME})

if(DEBUG)
    message(WARNING "Debug printf() messages enabled from harp core to UART \
            with baud rate 921600.")
    pico_enable_stdio_usb(${PROJECT_NAME} 1)
    pico_enable_stdio_uart(${PROJECT_NAME} 0)
            
endif()
