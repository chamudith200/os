# Simple 32-bit Kernel

A small x86 operating system written from scratch. A custom two-stage BIOS bootloader switches the processor from 16-bit real mode to 32-bit protected mode, loads a C kernel from disk, and transfers control to it. The kernel is freestanding and does not depend on the host's standard library.

## Overview

The bootloader is written in NASM assembly. It enables the A20 line, loads a flat global descriptor table, and performs the mode switch before jumping to the kernel entry point at `0x10000`.

The kernel is written in C. It provides a VGA text-mode driver for an 80×25 display, supporting colored output, cursor control, and the common control characters, including line wrapping and scrolling. It also includes a minimal C library in `lib/string.h`, which implements `memcpy`, `memmove`, `memset`, and `memcmp`.

## Requirements

On Debian or Ubuntu:

```bash
sudo apt update
sudo apt install build-essential gcc-multilib nasm qemu-system-x86
```

## Usage

Build the bootable disk image:

```bash
make
```

Build and launch the image in QEMU:

```bash
make run
```

Remove build output:

```bash
make clean
```

Expected output: [describe what appears on screen after `make run`].

## Boot Sequence

1. The BIOS loads the first 512 bytes of the bootloader to `0x7C00`. The source is `src/boot/boot.asm`.
2. The first stage loads the remaining bootloader code and the kernel from disk.
3. The bootloader enables the A20 line, loads the GDT, and switches to 32-bit protected mode.
4. Control transfers to the kernel entry point at `0x10000`. The kernel source is in `src/kernel/`.
5. The kernel writes to VGA text memory at `0xB8000`.

## Status

This project is an active prototype. It builds and runs under QEMU.

## Contributing

Contributions are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md) for the workflow and [CODING_STYLE.md](CODING_STYLE.md) for code conventions.

## License

Released under the MIT License. See [LICENSE](LICENSE).
