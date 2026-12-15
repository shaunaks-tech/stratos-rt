# Yocto Project Setup (`meta-stratos-rt`)

This directory contains the custom Yocto layer and reproducible [kas](https://kas.readthedocs.io/) build manifests for **stratos-rt**, a minimal real-time embedded Linux distribution.

## Why Yocto + `kas`?

Instead of manually editing `bblayers.conf` and `local.conf` and cloning layers by hand, `kas` reads a YAML manifest (`yocto/kas/qemuarm64.yml`), fetches the exact Yocto `scarthgap` (LTS) layers, configures BitBake, and builds the image reproducibly.

## Prerequisites

1. Install `kas` (inside a Python virtualenv or via pipx):
   ```bash
   pipx install kas
   # or: python3 -m pip install --user kas
   ```
2. Make sure standard Yocto host packages are installed (see the [Yocto Quick Build Guide](https://docs.yoctoproject.org/brief-yoctoprojectqs/index.html)), and have ~50 GB free disk space for the first build (subsequent builds reuse `sstate-cache`).

## Build & Boot on QEMU ARM64

From the repository root:

```bash
# Build the RT image (kernel + rootfs + stratos-rt-fsw daemon)
kas build yocto/kas/qemuarm64.yml

# Launch an interactive BitBake shell and boot the image in QEMU
kas shell yocto/kas/qemuarm64.yml -c "runqemu qemuarm64 nographic"
```

Once booted in QEMU (login as `root`, no password):

```bash
# Check that the PREEMPT_RT kernel is running
uname -a

# Inspect the flight & guidance daemon managed by systemd
systemctl status fgd
journalctl -u fgd -f

# Measure real-time scheduler latency with cyclictest (from rt-tests)
cyclictest --mlockall --smp --priority=80 --interval=200 --distance=0 -D 10s
```

## Swapping in an FPGA SoC Board Later

Because `meta-stratos-rt` is hardware-agnostic (distro + flight software + RT kernel fragment), moving to a real FPGA SoC only requires adding a vendor BSP layer:

1. Copy `yocto/kas/fpga-bsp-template.yml` to your target board file (e.g., `yocto/kas/zynqmp.yml` or `yocto/kas/cyclone5.yml`).
2. Uncomment the matching BSP repo (`meta-xilinx` or `meta-intel-fpga`) and set `machine:`.
3. Add a Device Tree overlay in `meta-stratos-rt` exposing your AXI4-Lite peripheral (from `hw/rtl/`) to Linux UIO (`/dev/uio0`).
4. Implement `UioFpgaBridge` against `stratos_rt::hal::IFpgaBridge` to `mmap()` those registers.
