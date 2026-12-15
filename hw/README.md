# FPGA Programmable Logic (`hw/`)

This directory holds the SystemVerilog RTL that runs in the FPGA Programmable Logic (PL) fabric alongside the ARM Processing System (PS) running real-time Linux.

## Directory Layout

- `rtl/` — Synthesizable SystemVerilog modules. Starts with `flight_regs_axi_lite.sv`, a minimal AXI4-Lite slave register file whose offsets match `fsw/include/stratos-rt/hal/fpga_bridge.hpp`.
- `sim/` — Simulation testbenches (e.g., Verilator, Cocotb, or Icarus Verilog).
- `constraints/` — Pinout and timing constraints (`.xdc` for AMD/Xilinx, `.sdc`/`.qsf` for Intel/Altera) once a target board is selected.

## How Linux Talks to Your RTL

1. Your AXI4-Lite peripheral is mapped into the SoC's physical address space (for example, `0xA000_0000` on ZynqMP or `0xFF20_0000` on Cyclone V).
2. A Device Tree entry binds that physical address range to Linux's **UIO** (`generic-uio`) driver, which exposes `/dev/uio0`.
3. The C++ flight daemon (`fgd`) calls `mmap()` on `/dev/uio0` once at startup and reads/writes those registers directly from userspace with deterministic latency (no syscall per register access).
4. Optional hardware interrupts (e.g., IMU data-ready or deterministic FPGA tick timer) can wake the RT thread by blocking on `read(/dev/uio0)`.
