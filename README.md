# stratos-rt

A real-time embedded Linux (Yocto + `PREEMPT_RT`) flight and guidance software stack designed for SoC FPGAs, structured around a C++20 real-time daemon (`fgd`), lock-free SPSC telemetry handoff, and a SystemVerilog AXI4-Lite peripheral.

Starts on **host Linux / macOS** and **QEMU ARM64**, with the FPGA BSP cleanly swappable once target hardware is selected.

## Repository Layout

```text
stratos-rt/
├── fsw/                 # C++20 on-device flight & guidance daemon (fgd) + unit tests
├── hw/                  # SystemVerilog RTL stub (AXI4-Lite register block), sim, constraints
├── yocto/               # Custom Yocto layer (meta-stratos-rt) + kas build manifests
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

## Quick Start (Host macOS — Apple Silicon)

Day-to-day `fsw/` C++20 development runs natively on macOS using Apple Clang (`/usr/bin/clang++`), CMake, and Ninja:

```bash
brew install cmake ninja
cmake --preset macos-debug
cmake --build --preset macos-debug
ctest --preset macos-debug
./build/macos-debug/fsw/fgd
```

For `clangd` LSP support in Neovim or Zed, link the generated compilation database at the repo root (already gitignored):

```bash
ln -sf build/macos-debug/compile_commands.json compile_commands.json
```

> **Note on Yocto & Linux `PREEMPT_RT` on macOS:** Yocto/BitBake requires Linux and a case-sensitive filesystem, and `PREEMPT_RT` / `SCHED_FIFO` / `cyclictest` require a Linux kernel. On Apple Silicon, run Milestone 2 (Yocto + QEMU ARM64) inside an ARM64 Linux VM (e.g., [OrbStack](https://orbstack.dev/) or [Lima](https://lima-vm.io/) with a case-sensitive `ext4` disk for `yocto/build`), while continuing to edit and iterate on `fsw/` natively on macOS.

## Building the Real-Time Yocto Image (QEMU ARM64)

See [yocto/README.md](yocto/README.md) for `kas` + QEMU instructions and how to swap in an AMD/Xilinx or Intel/Altera FPGA BSP layer later.

## Further Reading

- [docs/architecture.md](docs/architecture.md) — System data flow, RT Linux concepts, and milestone roadmap.
- [hw/README.md](hw/README.md) — How the SystemVerilog AXI4-Lite RTL connects to Linux userspace via UIO.
