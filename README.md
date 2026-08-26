# RegenOS

RegenOS is an experimental operating system built from scratch. The current
prototype is a small, freestanding 32-bit x86 kernel written in C and assembly.
It boots through GRUB using Multiboot 1 and writes directly to the VGA text
buffer.

The long-term goal is a complete x86-64 Unix-like, networked, and self-hosting
operating system distribution. See [ROADMAP.md](ROADMAP.md) for the planned
architecture and milestones.

## Current status

The kernel currently:

- boots in 32-bit protected mode from a Multiboot-compatible bootloader;
- initializes an 80x25 VGA text terminal;
- supports text output, newlines, and scrolling; and
- continuously prints an incrementing counter in QEMU.

This is an early development build and is not intended for general use.

## Requirements

Building and running RegenOS requires a Linux development environment with:

- Clang with the `i686-elf` target;
- GNU binutils (`as` and `ld`) with 32-bit ELF support;
- GNU Make;
- GRUB utilities (`grub-file` and `grub-mkrescue`);
- xorriso; and
- QEMU (`qemu-system-i386`).

## Build and run

Build the bootable ISO:

```sh
make
```

Verify that the kernel has a valid Multiboot header:

```sh
make check
```

Boot the ISO through GRUB in QEMU:

```sh
make run
```

For a faster development cycle, boot the kernel directly without generating an
ISO or displaying the GRUB menu:

```sh
make run-kernel
```

Remove generated files with:

```sh
make clean
```

The build produces `RegenOS` (the kernel ELF) and `RegenOS.iso` (the bootable
image).
