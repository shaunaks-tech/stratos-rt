# Stratos-RT Architecture & Systems Primer

This document bridges embedded/HDL intuition with Linux real-time systems programming as you build out `stratos-rt`.

## High-Level Data Flow

```text
+-----------------------------------------------------------------------+
|                       SoC FPGA (or QEMU ARM64)                        |
|                                                                       |
|  +---------------------------+     +-------------------------------+  |
|  | Processing System (PS)    |     | Programmable Logic (PL / RTL) |  |
|  | Yocto Linux (PREEMPT_RT)  |     |                               |  |
|  |                           |     |  flight_regs_axi_lite.sv      |  |
|  |  fgd (systemd daemon)     |     |   - IMU / sensor interface    |  |
|  |   +-------------------+   | AXI |   - Actuator PWM / safety     |  |
|  |   | RT Guidance Loop  |<==+=====+==>  register bank (MMIO)      |  |
|  |   | (SCHED_FIFO, pin) |   |Lite |                               |  |
|  |   +---------+---------+   |     +-------------------------------+  |
|  |             |             |                                        |
|  |             | wait-free   |                                        |
|  |             | SPSC ring   |                                        |
|  |             v             |                                        |
|  |   +-------------------+   |                                        |
|  |   | Non-RT Telemetry  |   |                                        |
|  |   | (log / disk / net)|   |                                        |
|  |   +-------------------+   |                                        |
|  +---------------------------+                                        |
+-----------------------------------------------------------------------+
```

## Key Computer Systems Concepts Used Here

1. **PREEMPT_RT Linux Kernel (`linux-yocto-rt`)**
   Standard Linux prioritizes average throughput and allows kernel code to hold non-preemptible spinlocks. `PREEMPT_RT` converts most spinlocks into sleeping mutexes with priority inheritance and runs interrupt handlers as threads, bounding worst-case scheduling latency so a high-priority `SCHED_FIFO` flight thread can wake up predictably.

2. **Preventing Page Faults (`mlockall`)**
   Linux loads memory lazily and can reclaim pages under memory pressure. A major page fault inside a control loop causes millisecond-scale stalls. Calling `mlockall(MCL_CURRENT | MCL_FUTURE)` at startup pins all daemon memory into RAM.

3. **Drift-Free Periodic Scheduling (`clock_nanosleep` + `TIMER_ABSTIME`)**
   Sleeping for a *relative* 10 ms accumulates jitter every tick. Computing an *absolute* monotonic deadline (`next += period`) and sleeping with `TIMER_ABSTIME` keeps the average loop rate locked to the hardware clock.

4. **Lock-Free Telemetry Handoff (`SpscRingBuffer`)**
   If the RT control loop shared a `std::mutex` with a telemetry thread that writes to disk or stdout, priority inversion or I/O stalls could make the flight loop miss its deadline. Instead:
   - The RT thread is the **sole writer** (`write_idx_`); the telemetry thread is the **sole reader** (`read_idx_`).
   - `write_idx_` and `read_idx_` sit on separate 64-byte cache lines (`alignas(64)`) to prevent **false sharing** (cache-line bouncing between CPU cores).
   - `memory_order_release` on store paired with `memory_order_acquire` on load guarantees the consumer observes the complete `TelemetryFrame` payload without needing heavy full fences or mutexes.
   - If the buffer fills up, the producer increments `dropped_count_` and moves on — never blocking.

## Host Portability Boundary (Linux RT vs. macOS Dev)

`stratos-rt` targets embedded `PREEMPT_RT` Linux, so real-time OS primitives (`mlockall`, `SCHED_FIFO`, `clock_nanosleep` with `TIMER_ABSTIME`, `pthread_setaffinity_np`) are Linux-specific. To keep daily C++20 iteration fast on macOS without compromising the target runtime:

- Keep all platform-specific RT syscalls isolated inside `fsw/src/rt/rt_utils.cpp` behind `#if defined(__linux__)` / `#elif defined(__APPLE__)`.
- On macOS host builds, `rt_utils` provides non-RT development fallbacks (monotonic `std::this_thread::sleep_until` and logged no-ops for memory locking / CPU pinning), while `TelemetryFrame`, `SpscRingBuffer`, `GuidanceController`, and `SimFpgaBridge` remain 100% portable C++20.
- Full RT behavior (`SCHED_FIFO`, `mlockall`, `systemd`, `cyclictest`, and Yocto builds) is validated on Linux (or an ARM64 Linux VM on Apple Silicon).

## Suggested Next Milestones

1. **Host iteration**: Expand `GuidanceController` (e.g., 6-DoF state, EKF/estimator, mode state machine) and add unit tests under `fsw/tests/`.
2. **QEMU ARM64 + Yocto**: Build `stratos-rt-image` via `kas`, boot in QEMU, verify `fgd.service` under `systemd`, and benchmark latency with `cyclictest`.
3. **Separate telemetry daemon (optional)**: Place `SpscRingBuffer` inside POSIX shared memory (`shm_open` + `mmap`) so telemetry storage/downlink can crash or restart independently of `fgd`.
4. **Real FPGA SoC bring-up**: Pick a board (e.g., Zynq-7000 / ZynqMP / Cyclone V), add its Yocto BSP via `yocto/kas/fpga-bsp-template.yml`, synthesize `hw/rtl/flight_regs_axi_lite.sv`, expose it via Linux UIO (`/dev/uio0`), and implement `UioFpgaBridge`.
