# VGA Text-Mode Operating System

A small 32-bit x86 operating system prototype that boots from a custom BIOS bootloader and prints text using VGA text mode.

## Features

- Two-stage boot process
- Switches from 16-bit real mode to 32-bit protected mode
- Loads the kernel from disk into memory at `0x10000`
- Minimal freestanding C kernel
- VGA text output with:
  - Foreground and background colors
  - Cursor control
  - Character and string output
  - Newlines, carriage returns, tabs, backspace, wrapping, and scrolling

## Project Structure

```text
.
├── makefile
├── bin/
├── lib/
│   ├── io.h
│   ├── types.h
│   └── vga.h
└── src/
    ├── boot/
    │   └── boot.asm
    └── kernel/
        ├── kernel_entry.asm
        ├── kernel.c
        ├── linker.ld
        └── vga.c
```

## Requirements

Install NASM, GCC toolchain support for 32-bit ELF binaries, GNU LD, Make, and QEMU.

On Debian or Ubuntu:

```bash
sudo apt update
sudo apt install build-essential gcc-multilib nasm qemu-system-x86
```

## Build

Build the bootable disk image:

```bash
make
```

This creates `bin/os.img`. Intermediate files are placed in `bin/`:

- `bin/boot.bin` — 1 KiB boot sector image
- `bin/kernel.bin` — linked flat binary kernel
- `bin/os.img` — final 32,280-byte bootable disk image

## Run with QEMU

Build and launch the OS:

```bash
make run
```

You can also run the image directly:

```bash
qemu-system-x86_64 -drive format=raw,file=bin/os.img
```

## Cleanup

Remove generated binaries:

```bash
make clean
```

## Boot and Memory Layout

1. The BIOS loads the first 512 bytes into memory at `0x7C00`.
2. The two-sector bootloader code loads the remaining boot-sector image and kernel sectors.
3. The bootloader enables A20, loads a flat GDT, and switches to 32-bit protected mode.
4. Execution is transferred to the kernel entry point at `0x10000`.
5. VGA text memory is mapped at `0xB8000` and displayed in an 80×25 character mode.
