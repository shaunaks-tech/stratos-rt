cmake_minimum_required(VERSION 3.20)

project(stratos-rt
    VERSION 0.1.0
    DESCRIPTION "Real-time embedded Linux flight and guidance software for SoC FPGA"
    LANGUAGES CXX
)

option(STRATOS_RT_BUILD_TESTS "Build unit tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(STRATOS_RT_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(fsw)
