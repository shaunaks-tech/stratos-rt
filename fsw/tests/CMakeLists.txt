add_executable(test_spsc_ring_buffer
    test_spsc_ring_buffer.cpp
)

target_link_libraries(test_spsc_ring_buffer
    PRIVATE
        stratos_rt_core
)

target_compile_options(test_spsc_ring_buffer
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_test(NAME spsc_ring_buffer COMMAND test_spsc_ring_buffer)

add_executable(test_telemetry_frame
    test_telemetry_frame.cpp
)

target_link_libraries(test_telemetry_frame
    PRIVATE
        stratos_rt_core
)

target_compile_options(test_telemetry_frame
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_test(NAME telemetry_frame COMMAND test_telemetry_frame)
