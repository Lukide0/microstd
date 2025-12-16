cmake_minimum_required(VERSION 3.23)

set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/toolchain/avr.cmake")

project(microstd VERSION 0.1.0 LANGUAGES CXX ASM)

include(cmake/bootstrap.cmake)

# -----------------------------------------------------------------------------
# Set options
set(MICROSTD_MCU "atmega328p" CACHE STRING "MCU")
set(MICROSTD_FCPU "16000000" CACHE STRING "FCPU")

option(MICROSTD_BUILD_EXAMPLES "" ON)


# -----------------------------------------------------------------------------
# Target

add_library(${PROJECT_NAME} INTERFACE)

target_include_directories(${PROJECT_NAME} INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_20)

set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_EXTENSIONS OFF
)

string(TOUPPER "${CMAKE_BUILD_TYPE}" MICROSTD_BUILD_TYPE)
if (MICROSTD_BUILD_TYPE STREQUAL "DEBUG")
    target_compile_options(${PROJECT_NAME} INTERFACE -fconcepts-diagnostics-depth=2)
endif()

# -----------------------------------------------------------------------------

add_subdirectory(include/microstd)

# -----------------------------------------------------------------------------
# Examples

if (${MICROSTD_BUILD_EXAMPLES})
    add_subdirectory(examples)
endif()
