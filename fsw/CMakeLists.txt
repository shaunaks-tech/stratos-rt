cmake_minimum_required(VERSION 3.20)

find_package(Threads REQUIRED)

add_library(stratos_rt_core STATIC
    src/rt/rt_utils.cpp
    src/hal/sim_fpga_bridge.cpp
    src/gnc/guidance_controller.cpp
)

target_include_directories(stratos_rt_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(stratos_rt_core PUBLIC cxx_std_20)
target_compile_options(stratos_rt_core
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

target_link_libraries(stratos_rt_core
    PUBLIC
        Threads::Threads
)

add_executable(fgd
    src/main.cpp
)

target_link_libraries(fgd
    PRIVATE
        stratos_rt_core
)

target_compile_options(fgd
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

include(GNUInstallDirs)
install(TARGETS fgd
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(STRATOS_RT_BUILD_TESTS)
    add_subdirectory(tests)
endif()
