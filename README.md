# autosystem

A real-time embedded Linux (Yocto + `PREEMPT_RT`) flight and guidance software stack designed for SoC FPGAs, structured around a C++20 real-time daemon (`fgd`), lock-free SPSC telemetry handoff, and a SystemVerilog AXI4-Lite peripheral.

Starts on **host Linux** and **QEMU ARM64**, with the FPGA BSP cleanly swappable once target hardware is selected.

## Repository Layout

```text
autosystem/
├── fsw/                 # C++20 on-device flight & guidance daemon (fgd) + unit test stubs
├── hw/                  # SystemVerilog RTL stub (AXI4-Lite register block), sim, constraints
├── yocto/               # Custom Yocto layer (meta-autosystem) + kas build manifests
└── docs/                # Architecture notes and real-time Linux systems primer
```

## Quick Start (Host Linux)

Configure, build, and run tests using CMake presets:

```bash
cmake --preset host-debug
cmake --build --preset host-debug
ctest --preset host-debug
./build/host-debug/fsw/fgd
```

## Building the Real-Time Yocto Image (QEMU ARM64)

See [yocto/README.md](yocto/README.md) for `kas` + QEMU instructions and how to swap in an AMD/Xilinx or Intel/Altera FPGA BSP layer later.

## Further Reading

- [docs/architecture.md](docs/architecture.md) — System data flow, RT Linux concepts, and milestone roadmap.
- [hw/README.md](hw/README.md) — How the SystemVerilog AXI4-Lite RTL connects to Linux userspace via UIO.
