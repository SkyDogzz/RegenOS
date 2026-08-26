# RegenOS — Operating System & Distribution Roadmap

> A complete x86-64 Unix-like operating system built from scratch in C and C++, evolving from a 42 KFS-style kernel into a bootable, networked, self-hosting distribution.

## Project vision

RegenOS is not intended to be a themed Linux distribution. The long-term goal is to build the complete stack:

```text
UEFI boot
  -> bootloader
  -> x86-64 kernel
  -> processes, memory, filesystems, networking, drivers
  -> system calls
  -> libc
  -> init and services
  -> shell and userland
  -> compiler and build tools
  -> package manager
  -> graphical environment
  -> installer and live image
```

The project may temporarily use existing components while each subsystem is being developed. Every temporary dependency must have a documented replacement boundary.

## Core principles

- [ ] Prefer understanding and ownership over maximum short-term convenience.
- [ ] Keep the kernel, userspace, toolchain, and distribution tooling separate.
- [ ] Develop against QEMU first; test real hardware only after a feature is stable.
- [ ] Keep serial logs, deterministic builds, and reproducible test cases for every subsystem.
- [ ] Never silently depend on host headers, host libraries, or host filesystem behavior.
- [ ] Make failures observable: assertions, panic reports, logs, tracing, and debuggers are features.
- [ ] Document architectural decisions before large subsystems are implemented.
- [ ] Keep the first implementation simple, then optimize only with measurements.
- [ ] Preserve a bootable checkpoint after every major milestone.
- [ ] Treat security, recovery, and data integrity as first-class requirements.

## Initial technical decisions

- [ ] Target architecture: x86-64.
- [ ] Target firmware: UEFI first; legacy BIOS is optional.
- [ ] Development host: Linux.
- [ ] Emulator: QEMU.
- [ ] Firmware emulator: OVMF.
- [ ] Debugger: GDB through the QEMU stub.
- [ ] Kernel language: freestanding C with small architecture-specific assembly sections.
- [ ] Tools and higher-level components: C++ where it improves safety or abstraction.
- [ ] Build model: cross-compilation with an isolated sysroot.
- [ ] Initial bootloader: Limine or a small dedicated UEFI loader.
- [ ] Initial storage format: raw disk image containing a GPT partition table.
- [ ] Initial filesystem: initramfs, followed by a simple native filesystem.
- [ ] Initial graphics: UEFI framebuffer; a real GPU driver is a later milestone.
- [ ] Initial network device: QEMU virtio-net.
- [ ] Initial disk device: QEMU virtio-blk.
- [ ] Initial terminal: serial console plus framebuffer console.
- [ ] Initial process model: ELF executables with a Unix-like file descriptor API.

## Definition of done for the first public release

- [ ] Boots in QEMU from a generated disk image.
- [ ] Boots on at least one real x86-64 machine without destroying existing data.
- [ ] Starts a userspace init process.
- [ ] Provides a working shell.
- [ ] Supports files, directories, permissions, pipes, redirections, and processes.
- [ ] Runs several native user programs.
- [ ] Has automated tests for kernel-independent code.
- [ ] Has a documented build from a clean Linux host.
- [ ] Produces a live image and an installer image.
- [ ] Can recover from a failed userspace service.
- [ ] Has a versioned release format and changelog.

---

# Milestone 0 — Project foundation

## Repository structure

- [ ] Create the repository.
- [ ] Add this roadmap as `ROADMAP.md`.
- [ ] Add a concise `README.md` after the first boot milestone.
- [ ] Add `LICENSE`.
- [ ] Add `CODE_OF_CONDUCT.md`.
- [ ] Add `CONTRIBUTING.md`.
- [ ] Add `SECURITY.md`.
- [ ] Add `CHANGELOG.md`.
- [ ] Add `docs/` for architecture and design documents.
- [ ] Add `scripts/` for host-side build and image tooling.
- [ ] Add `toolchain/` for cross-compiler configuration.
- [ ] Add `kernel/` for the kernel.
- [ ] Add `libc/` for the C library.
- [ ] Add `userland/` for native programs.
- [ ] Add `ports/` for imported or third-party software.
- [ ] Add `packaging/` for packages, repositories, and images.
- [ ] Add `tests/` for host-side and guest-side tests.

## Documentation

- [ ] Write the project scope and non-goals.
- [ ] Write the first architecture document.
- [ ] Define kernel/user boundary rules.
- [ ] Define the system call naming convention.
- [ ] Define error-code conventions.
- [ ] Define interrupt and synchronization rules.
- [ ] Define memory ownership rules.
- [ ] Define coding style for C, C++, and assembly.
- [ ] Define naming conventions for public APIs.
- [ ] Define what is allowed in interrupt context.
- [ ] Define what is allowed before the memory allocator is ready.
- [ ] Record every important decision in an ADR file.
- [ ] Create a glossary for architecture-specific terms.

## Host tooling

- [ ] Verify GCC or Clang availability.
- [ ] Install binutils for the target architecture.
- [ ] Install QEMU.
- [ ] Install OVMF.
- [ ] Install GDB.
- [ ] Install NASM or an equivalent assembler if required.
- [ ] Install `make` or create a custom build driver later.
- [ ] Install image tools such as `parted`, `sfdisk`, `mtools`, and `xorriso`.
- [ ] Install `clang-format` or document why formatting is manual.
- [ ] Install static analysis tools.
- [ ] Install code coverage tools for host-side libraries.
- [ ] Create a `doctor` script that checks every dependency.
- [ ] Make the build fail with a useful message when a dependency is missing.

## Build system

- [ ] Create a host-tools build target.
- [ ] Create a cross-compiler build target.
- [ ] Create a freestanding kernel build target.
- [ ] Create a userspace sysroot target.
- [ ] Create a disk-image target.
- [ ] Create a QEMU run target.
- [ ] Create a QEMU debug target.
- [ ] Create a serial-log target.
- [ ] Create a clean target.
- [ ] Create a rebuild-from-zero target.
- [ ] Generate dependency files.
- [ ] Support debug and release configurations.
- [ ] Support address sanitizer for host tools.
- [ ] Support undefined-behavior sanitizer for host tools.
- [ ] Embed Git version information in images.
- [ ] Make builds independent of the current working directory.
- [ ] Make builds work from a path containing spaces.
- [ ] Add a CI job that builds on a clean Linux runner.

## Quality gates

- [ ] Reject compiler warnings in kernel code.
- [ ] Run formatting checks in CI.
- [ ] Run host-side unit tests in CI.
- [ ] Boot the image automatically in QEMU in CI.
- [ ] Capture serial output from CI boots.
- [ ] Add a timeout to every boot test.
- [ ] Archive failed disk images and serial logs.
- [ ] Add a smoke-test program executed inside the guest.

---

# Milestone 1 — Cross-toolchain and sysroot

## Cross-compiler

- [ ] Decide whether the initial compiler is GCC or Clang/LLVM.
- [ ] Build target binutils for `x86_64-regenos`.
- [ ] Build a freestanding target compiler.
- [ ] Configure the compiler without assuming a host libc.
- [ ] Build `libgcc` or compiler runtime support.
- [ ] Verify the compiler emits the expected ABI.
- [ ] Add a compiler test that produces a freestanding object file.
- [ ] Add an assembly test.
- [ ] Add a linker-script test.
- [ ] Add a C++ freestanding compilation test.
- [ ] Document which compiler built each release.

## Sysroot

- [ ] Create `/sysroot/include`.
- [ ] Create `/sysroot/lib`.
- [ ] Create `/sysroot/bin`.
- [ ] Create `/sysroot/usr/include`.
- [ ] Create `/sysroot/usr/lib`.
- [ ] Separate kernel headers from libc headers.
- [ ] Export only stable userspace ABI headers.
- [ ] Verify that a userspace object never includes host headers.
- [ ] Verify that a userspace binary never links against host libraries.
- [ ] Add a sysroot inspection command.

---

# Milestone 2 — Bootloader and early kernel

## Boot

- [ ] Choose Limine, a custom UEFI loader, or another documented loader.
- [ ] Load the kernel ELF image.
- [ ] Pass a boot information structure to the kernel.
- [ ] Pass the memory map.
- [ ] Pass framebuffer information.
- [ ] Pass ACPI RSDP information.
- [ ] Pass the kernel command line.
- [ ] Pass initramfs location and size.
- [ ] Validate every bootloader pointer before using it.
- [ ] Enter the expected long-mode environment.
- [ ] Establish a known stack.
- [ ] Jump to the C kernel entry point.
- [ ] Halt cleanly if boot information is invalid.

## Early output

- [ ] Implement serial output through COM1.
- [ ] Implement serial hexadecimal output.
- [ ] Implement serial decimal output.
- [ ] Implement a minimal early logger.
- [ ] Implement framebuffer pixel output.
- [ ] Implement a basic bitmap-font console.
- [ ] Add log levels.
- [ ] Add timestamps once a timer exists.
- [ ] Add CPU identifiers once SMP exists.
- [ ] Make panic output available through serial and framebuffer.

## Kernel image

- [ ] Write a linker script.
- [ ] Place boot code, text, read-only data, data, and BSS explicitly.
- [ ] Export kernel section boundaries.
- [ ] Add build IDs.
- [ ] Add symbols for GDB.
- [ ] Verify section alignment.
- [ ] Verify stack alignment according to the ABI.
- [ ] Add a kernel map file.
- [ ] Add a size report.
- [ ] Add a kernel image validation tool.

---

# Milestone 3 — CPU architecture and interrupts

## CPU setup

- [ ] Detect CPU features with CPUID.
- [ ] Store CPU feature flags.
- [ ] Configure the GDT.
- [ ] Configure kernel code and data segments.
- [ ] Configure user code and data segments.
- [ ] Configure the Task State Segment.
- [ ] Configure per-CPU stacks.
- [ ] Configure the syscall entry mechanism.
- [ ] Add CPU feature diagnostics.

## Exceptions

- [ ] Create exception stubs.
- [ ] Create a common interrupt entry path.
- [ ] Save all required registers.
- [ ] Restore registers correctly.
- [ ] Decode exception frames.
- [ ] Handle divide-by-zero.
- [ ] Handle invalid opcode.
- [ ] Handle general protection faults.
- [ ] Handle page faults.
- [ ] Handle double faults with a dedicated stack.
- [ ] Handle machine-check exceptions where practical.
- [ ] Print a register dump.
- [ ] Print a stack trace.
- [ ] Print the current process when available.
- [ ] Panic safely when recovery is impossible.

## Interrupt controllers

- [ ] Detect legacy PIC.
- [ ] Mask legacy PIC.
- [ ] Implement local APIC support.
- [ ] Implement I/O APIC support.
- [ ] Remap interrupt vectors.
- [ ] Route IRQs to CPUs.
- [ ] Support interrupt masking and unmasking.
- [ ] Add spurious interrupt handling.
- [ ] Add interrupt statistics.
- [ ] Document interrupt-context restrictions.

---

# Milestone 4 — Memory management

## Physical memory

- [ ] Parse the UEFI memory map.
- [ ] Reserve the kernel image.
- [ ] Reserve bootloader data.
- [ ] Reserve framebuffer memory.
- [ ] Reserve ACPI regions correctly.
- [ ] Reserve the page-zero region.
- [ ] Implement a physical page allocator.
- [ ] Support contiguous page allocation.
- [ ] Support page freeing.
- [ ] Add allocator integrity checks.
- [ ] Add memory usage statistics.
- [ ] Add a physical-memory debug command.

## Virtual memory

- [ ] Create the initial page tables.
- [ ] Map the kernel into a higher-half address space if selected.
- [ ] Map physical memory for kernel access.
- [ ] Implement page-table walking.
- [ ] Implement map and unmap operations.
- [ ] Implement page permissions.
- [ ] Implement user/kernel address separation.
- [ ] Implement copy-on-write foundations.
- [ ] Implement page-fault decoding.
- [ ] Implement guard pages.
- [ ] Implement lazy allocation.
- [ ] Flush TLB entries correctly.
- [ ] Add address-space destruction.
- [ ] Add virtual-memory diagnostics.

## Kernel heap

- [ ] Implement a bootstrap allocator.
- [ ] Implement a page-backed kernel heap.
- [ ] Implement `kmalloc`.
- [ ] Implement `kcalloc`.
- [ ] Implement `krealloc`.
- [ ] Implement `kfree`.
- [ ] Detect double frees.
- [ ] Detect heap corruption.
- [ ] Add red zones in debug builds.
- [ ] Add allocation tracing.
- [ ] Add slab or size-class allocation later.
- [ ] Benchmark allocator behavior.

## Userspace memory

- [ ] Create an address-space object.
- [ ] Map executable segments.
- [ ] Map stack memory.
- [ ] Map argument and environment memory.
- [ ] Map shared libraries later.
- [ ] Implement `brk` or an equivalent heap interface.
- [ ] Implement `mmap`.
- [ ] Implement `munmap`.
- [ ] Implement protection changes.
- [ ] Handle invalid user pointers safely.

---

# Milestone 5 — Timers, scheduling, and processes

## Timekeeping

- [ ] Initialize PIT or HPET.
- [ ] Detect and initialize the TSC.
- [ ] Calibrate a monotonic clock.
- [ ] Implement nanosecond or microsecond kernel time.
- [ ] Implement sleep queues.
- [ ] Implement timer callbacks.
- [ ] Implement `clock_gettime`.
- [ ] Implement `nanosleep`.
- [ ] Add wall-clock support through RTC initially.
- [ ] Add NTP synchronization after networking exists.

## Scheduler

- [ ] Define the thread state machine.
- [ ] Implement kernel threads.
- [ ] Implement context switching.
- [ ] Implement a run queue.
- [ ] Implement round-robin scheduling.
- [ ] Add priorities.
- [ ] Add blocked and sleeping states.
- [ ] Add per-CPU run queues later.
- [ ] Add load balancing later.
- [ ] Add scheduler tracing.
- [ ] Test starvation behavior.
- [ ] Test timer accuracy under load.

## Processes and threads

- [ ] Define process and thread structures.
- [ ] Create process IDs.
- [ ] Create thread IDs.
- [ ] Implement kernel thread creation.
- [ ] Implement user process creation.
- [ ] Implement `fork` or a documented alternative.
- [ ] Implement `exec`.
- [ ] Implement `exit`.
- [ ] Implement `wait` and `waitpid`.
- [ ] Implement parent/child relationships.
- [ ] Implement process groups.
- [ ] Implement sessions and controlling terminals later.
- [ ] Implement environment storage.
- [ ] Implement command-line argument storage.
- [ ] Implement process limits.
- [ ] Add `/proc` process information later.

## Synchronization

- [ ] Implement spinlocks.
- [ ] Implement interrupt-safe locks.
- [ ] Implement mutexes.
- [ ] Implement semaphores.
- [ ] Implement condition variables.
- [ ] Implement wait queues.
- [ ] Implement atomic operations.
- [ ] Add lock-order documentation.
- [ ] Add deadlock diagnostics in debug builds.
- [ ] Test scheduler behavior with multiple CPUs.

---

# Milestone 6 — System call ABI

## ABI design

- [ ] Define syscall numbering.
- [ ] Define argument passing.
- [ ] Define return-value conventions.
- [ ] Define negative error handling.
- [ ] Define pointer validation rules.
- [ ] Define structure versioning.
- [ ] Define 32-bit compatibility policy.
- [ ] Generate syscall declarations from one source file.
- [ ] Document every syscall.
- [ ] Add an ABI compatibility test suite.

## Initial system calls

- [ ] `read`.
- [ ] `write`.
- [ ] `open`.
- [ ] `close`.
- [ ] `stat`.
- [ ] `fstat`.
- [ ] `lseek`.
- [ ] `mmap`.
- [ ] `munmap`.
- [ ] `brk`.
- [ ] `fork`.
- [ ] `execve`.
- [ ] `exit`.
- [ ] `waitpid`.
- [ ] `getpid`.
- [ ] `getppid`.
- [ ] `yield`.
- [ ] `nanosleep`.
- [ ] `clock_gettime`.
- [ ] `reboot`.
- [ ] `mount`.
- [ ] `umount`.
- [ ] `ioctl`.
- [ ] `pipe`.
- [ ] `dup`.
- [ ] `dup2`.
- [ ] `chdir`.
- [ ] `getcwd`.
- [ ] `uname`.
- [ ] `socket`.
- [ ] `connect`.
- [ ] `bind`.
- [ ] `listen`.
- [ ] `accept`.
- [ ] `send`.
- [ ] `recv`.

---

# Milestone 7 — Devices and drivers

## Driver framework

- [ ] Define a driver registration API.
- [ ] Define device identifiers.
- [ ] Define device lifetime rules.
- [ ] Define interrupt registration.
- [ ] Define DMA abstractions.
- [ ] Define device resource ownership.
- [ ] Add device enumeration logs.
- [ ] Add a device tree or device database.
- [ ] Add driver probing and removal.

## Mandatory early drivers

- [ ] Serial port.
- [ ] PS/2 keyboard.
- [ ] PS/2 mouse.
- [ ] PIT or HPET.
- [ ] RTC.
- [ ] PCI bus.
- [ ] UEFI framebuffer.
- [ ] ACPI table discovery.
- [ ] Local APIC.
- [ ] I/O APIC.
- [ ] CMOS access where needed.

## Storage drivers

- [ ] Virtio-blk.
- [ ] AHCI SATA.
- [ ] NVMe.
- [ ] USB host controller later.
- [ ] Removable-media detection.
- [ ] Block-device cache.
- [ ] Request queues.
- [ ] Asynchronous I/O foundations.
- [ ] Disk error reporting.
- [ ] Securely reject invalid block ranges.

## Input and display

- [ ] Input event abstraction.
- [ ] Keyboard layouts.
- [ ] Modifier handling.
- [ ] Mouse movement and buttons.
- [ ] Touchpad support later.
- [ ] Terminal virtual consoles.
- [ ] Framebuffer double buffering.
- [ ] Resolution detection.
- [ ] Basic font rendering.
- [ ] Display hotplug later.

---

# Milestone 8 — Virtual filesystem and storage

## VFS

- [ ] Define vnode/inode abstraction.
- [ ] Define file object abstraction.
- [ ] Define mount abstraction.
- [ ] Define superblock abstraction.
- [ ] Define directory iteration API.
- [ ] Define path lookup rules.
- [ ] Define permission checks.
- [ ] Define file offset semantics.
- [ ] Define blocking I/O semantics.
- [ ] Implement path normalization.
- [ ] Implement relative paths.
- [ ] Implement symbolic links.
- [ ] Implement mount namespaces later.

## Initial filesystems

- [ ] Initramfs reader.
- [ ] `devfs`.
- [ ] `procfs`.
- [ ] `sysfs` or an equivalent hardware tree.
- [ ] `tmpfs`.
- [ ] Read-only ISO filesystem support.
- [ ] Native writable filesystem.
- [ ] ext2 reader/writer.
- [ ] FAT32 reader/writer for EFI partitions.

## Native filesystem

- [ ] Define on-disk format.
- [ ] Define endianness.
- [ ] Define block size.
- [ ] Define inode format.
- [ ] Define directory format.
- [ ] Define free-space tracking.
- [ ] Define superblock backups.
- [ ] Implement formatter.
- [ ] Implement mount.
- [ ] Implement file creation.
- [ ] Implement file deletion.
- [ ] Implement directory creation.
- [ ] Implement truncation.
- [ ] Implement file growth.
- [ ] Implement hard links.
- [ ] Implement symbolic links.
- [ ] Implement permissions.
- [ ] Implement timestamps.
- [ ] Implement journaling.
- [ ] Implement checksums.
- [ ] Implement crash recovery.
- [ ] Create an offline filesystem checker.
- [ ] Create an offline filesystem repair tool.
- [ ] Add corruption-injection tests.

---

# Milestone 9 — libc and native userspace

## libc foundations

- [ ] Create startup objects.
- [ ] Implement `_start`.
- [ ] Implement `exit` handling.
- [ ] Implement system call wrappers.
- [ ] Implement `errno`.
- [ ] Implement memory functions.
- [ ] Implement string functions.
- [ ] Implement character classification.
- [ ] Implement integer conversion.
- [ ] Implement formatted output.
- [ ] Implement formatted input later.
- [ ] Implement environment functions.
- [ ] Implement process functions.
- [ ] Implement file functions.
- [ ] Implement directory functions.
- [ ] Implement time functions.
- [ ] Implement signals later.
- [ ] Implement locale policy.
- [ ] Implement dynamic allocation.
- [ ] Implement thread-local storage later.

## Native utilities

- [ ] `init`.
- [ ] `sh` or a custom shell.
- [ ] `echo`.
- [ ] `true`.
- [ ] `false`.
- [ ] `cat`.
- [ ] `cp`.
- [ ] `mv`.
- [ ] `rm`.
- [ ] `mkdir`.
- [ ] `rmdir`.
- [ ] `touch`.
- [ ] `pwd`.
- [ ] `cd` as a shell builtin.
- [ ] `ls`.
- [ ] `stat`.
- [ ] `find`.
- [ ] `grep`.
- [ ] `head`.
- [ ] `tail`.
- [ ] `sort`.
- [ ] `wc`.
- [ ] `cut`.
- [ ] `tr`.
- [ ] `tee`.
- [ ] `sleep`.
- [ ] `date`.
- [ ] `uname`.
- [ ] `ps`.
- [ ] `kill`.
- [ ] `mount`.
- [ ] `umount`.
- [ ] `dmesg`.
- [ ] `free`.
- [ ] `reboot`.
- [ ] `shutdown`.
- [ ] `clear`.
- [ ] `env`.
- [ ] `export` as a shell builtin.
- [ ] `which`.
- [ ] `id`.
- [ ] `login`.

## Shell

- [ ] Tokenizer.
- [ ] Quoting.
- [ ] Escaping.
- [ ] Environment expansion.
- [ ] Tilde expansion.
- [ ] Globbing.
- [ ] Command lookup.
- [ ] Builtins.
- [ ] Pipelines.
- [ ] Input redirection.
- [ ] Output redirection.
- [ ] Append redirection.
- [ ] Error redirection.
- [ ] Background jobs.
- [ ] Job control.
- [ ] Signals.
- [ ] History.
- [ ] Line editing.
- [ ] Tab completion.
- [ ] Script execution.
- [ ] Shell startup files.
- [ ] Exit-status propagation.
- [ ] Command substitution.
- [ ] Functions.
- [ ] Conditional execution.
- [ ] Loops.
- [ ] A shell parser test suite.

---

# Milestone 10 — Init, services, and security model

## Init system

- [ ] Start as PID 1.
- [ ] Mount essential virtual filesystems.
- [ ] Create device nodes.
- [ ] Configure hostname.
- [ ] Configure system clock.
- [ ] Start virtual terminals.
- [ ] Read service definitions.
- [ ] Start services in dependency order.
- [ ] Restart failed services.
- [ ] Reap orphaned processes.
- [ ] Handle shutdown.
- [ ] Handle reboot.
- [ ] Expose service status.
- [ ] Record boot logs.
- [ ] Add rescue mode.
- [ ] Add single-user mode.
- [ ] Add emergency shell.

## Users and permissions

- [ ] Define user IDs.
- [ ] Define group IDs.
- [ ] Implement file owner checks.
- [ ] Implement read/write/execute permissions.
- [ ] Implement setuid policy or explicitly defer it.
- [ ] Implement supplementary groups.
- [ ] Add `/etc/passwd` equivalent.
- [ ] Add `/etc/group` equivalent.
- [ ] Add password hashing only after a threat model exists.
- [ ] Implement login.
- [ ] Implement session setup.
- [ ] Implement privilege separation.
- [ ] Define root-equivalent capabilities.
- [ ] Add an audit log.
- [ ] Document security limitations.

---

# Milestone 11 — Networking

## Network device and packet layer

- [ ] Define packet-buffer ownership.
- [ ] Define network interface API.
- [ ] Implement virtio-net.
- [ ] Implement Ethernet framing.
- [ ] Implement MAC address handling.
- [ ] Implement ARP.
- [ ] Implement packet queues.
- [ ] Implement packet capture for debugging.
- [ ] Add network statistics.

## Protocols

- [ ] IPv4.
- [ ] ICMP.
- [ ] UDP.
- [ ] TCP.
- [ ] DHCP client.
- [ ] DNS client.
- [ ] Loopback interface.
- [ ] Routing table.
- [ ] Interface configuration.
- [ ] IPv6 foundations.
- [ ] Neighbor Discovery.
- [ ] TCP retransmission.
- [ ] TCP congestion control.
- [ ] TCP connection teardown.
- [ ] Socket abstraction.

## Network userspace

- [ ] `ip`-like utility.
- [ ] `ping`.
- [ ] `ifconfig` compatibility utility if desired.
- [ ] `route`.
- [ ] `dhcp`.
- [ ] `dns`.
- [ ] `netstat` or `ss`.
- [ ] HTTP client.
- [ ] HTTP server.
- [ ] Remote shell.
- [ ] Network configuration files.
- [ ] Network service supervision.
- [ ] Firewall framework.
- [ ] Packet-filter rules.
- [ ] TLS support through a port before writing cryptography from scratch.

---

# Milestone 12 — Package manager and distribution layer

## Package format

- [ ] Define package metadata format.
- [ ] Define package version syntax.
- [ ] Define architecture fields.
- [ ] Define dependency fields.
- [ ] Define conflicts and replacements.
- [ ] Define file ownership metadata.
- [ ] Define configuration-file handling.
- [ ] Define package hooks.
- [ ] Define package signatures.
- [ ] Define package reproducibility metadata.
- [ ] Implement package archive creation.
- [ ] Implement package archive extraction.
- [ ] Implement package validation.

## Package manager

- [ ] Install a local package.
- [ ] Remove a package.
- [ ] Query installed files.
- [ ] Query package metadata.
- [ ] List installed packages.
- [ ] Verify installed files.
- [ ] Upgrade a package.
- [ ] Roll back a package.
- [ ] Resolve dependencies.
- [ ] Detect dependency cycles.
- [ ] Maintain a package database.
- [ ] Download repository metadata.
- [ ] Verify repository signatures.
- [ ] Support multiple repositories.
- [ ] Support local repositories.
- [ ] Add transactional installation.
- [ ] Recover from interrupted installation.
- [ ] Add build-from-source recipes.

## Repository infrastructure

- [ ] Define repository layout.
- [ ] Create package index generation tools.
- [ ] Create repository signing tools.
- [ ] Create package build workers.
- [ ] Build packages in clean environments.
- [ ] Record source hashes.
- [ ] Record compiler and toolchain versions.
- [ ] Generate release manifests.
- [ ] Create a mirror-friendly repository format.
- [ ] Add a bootstrap repository containing the minimum system.

---

# Milestone 13 — Toolchain and self-hosting

## Development tools

- [ ] Port or build `make`.
- [ ] Port or build a shell capable of running build recipes.
- [ ] Port or build `sed`.
- [ ] Port or build `awk`.
- [ ] Port or build `grep`.
- [ ] Port or build `tar`.
- [ ] Port or build `gzip` or an equivalent compressor.
- [ ] Port or build `git` or a simpler source-control client.
- [ ] Port a text editor.
- [ ] Port a debugger client later.

## Compiler bootstrapping

- [ ] Cross-compile the first userspace programs from Linux.
- [ ] Build the target libc from the host.
- [ ] Build a compiler targeting RegenOS.
- [ ] Run the compiler inside QEMU.
- [ ] Compile a small C program inside RegenOS.
- [ ] Compile libc inside RegenOS.
- [ ] Rebuild the compiler inside RegenOS.
- [ ] Rebuild the complete userspace inside RegenOS.
- [ ] Compare host-built and guest-built artifacts.
- [ ] Document the complete bootstrap chain.
- [ ] Remove unnecessary host dependencies.
- [ ] Produce a self-hosting milestone image.

## Optional language support

- [ ] Add C++ runtime support.
- [ ] Port or build a C++ standard library subset.
- [ ] Test exceptions policy.
- [ ] Test RTTI policy.
- [ ] Test thread-local storage.
- [ ] Add a native Rust or Zig toolchain only if it serves the project.
- [ ] Create a RegenOS SDK for external application developers.

---

# Milestone 14 — Graphics and desktop

## Graphics foundation

- [ ] Define a pixel-format abstraction.
- [ ] Implement framebuffer mapping.
- [ ] Implement a 2D drawing library.
- [ ] Implement clipping.
- [ ] Implement rectangles and lines.
- [ ] Implement bitmap fonts.
- [ ] Implement alpha blending.
- [ ] Implement image loading.
- [ ] Implement double buffering.
- [ ] Implement damage tracking.
- [ ] Implement a basic compositor.

## Window system

- [ ] Define window handles.
- [ ] Define client/server protocol.
- [ ] Define input events.
- [ ] Define window lifecycle.
- [ ] Define clipboard behavior.
- [ ] Define focus behavior.
- [ ] Define resize behavior.
- [ ] Define cursor behavior.
- [ ] Implement a window manager.
- [ ] Implement a terminal emulator.
- [ ] Implement a basic GUI toolkit.
- [ ] Implement accessibility hooks.

## Optional GPU work

- [ ] Study DRM/KMS architecture.
- [ ] Add a virtio-gpu driver.
- [ ] Add modesetting.
- [ ] Add hardware cursor support.
- [ ] Add GPU command submission only after the software path is stable.
- [ ] Add 3D rendering only after 2D compositing is reliable.

---

# Milestone 15 — Installer, images, and releases

## Disk images

- [ ] Generate a GPT image.
- [ ] Create an EFI System Partition.
- [ ] Create a native root partition.
- [ ] Create a swap strategy or document its absence.
- [ ] Install the bootloader.
- [ ] Populate the initramfs.
- [ ] Populate the root filesystem.
- [ ] Set filesystem UUIDs.
- [ ] Validate partition boundaries.
- [ ] Add image size configuration.
- [ ] Add sparse-image support.
- [ ] Add compressed image publishing.

## Live environment

- [ ] Build a live image.
- [ ] Boot the live image in QEMU.
- [ ] Boot the live image from USB on test hardware.
- [ ] Add a live rescue shell.
- [ ] Add hardware diagnostics.
- [ ] Add log export.
- [ ] Add installation launch command.

## Installer

- [ ] Detect disks.
- [ ] Display destructive-operation warnings.
- [ ] Require explicit confirmation before formatting.
- [ ] Support manual partition selection.
- [ ] Support automatic partitioning.
- [ ] Create the EFI partition.
- [ ] Create the root filesystem.
- [ ] Copy the base system.
- [ ] Configure hostname.
- [ ] Configure users.
- [ ] Configure timezone.
- [ ] Configure locale.
- [ ] Configure networking.
- [ ] Install the bootloader.
- [ ] Generate the filesystem table.
- [ ] Verify the installed system before rebooting.
- [ ] Provide rollback or recovery instructions.

## Release engineering

- [ ] Define semantic versioning policy.
- [ ] Define stable and development channels.
- [ ] Generate checksums.
- [ ] Sign releases.
- [ ] Publish source archives.
- [ ] Publish toolchain metadata.
- [ ] Publish reproducible-build instructions.
- [ ] Publish known hardware limitations.
- [ ] Publish upgrade instructions.
- [ ] Maintain release notes.

---

# Milestone 16 — Reliability, testing, and observability

## Kernel testing

- [ ] Unit-test pure C algorithms on the host.
- [ ] Unit-test allocators.
- [ ] Unit-test parsers.
- [ ] Unit-test filesystem metadata logic.
- [ ] Unit-test packet parsing.
- [ ] Fuzz syscall argument decoding.
- [ ] Fuzz filesystem image parsing.
- [ ] Fuzz ELF parsing.
- [ ] Add randomized scheduler tests.
- [ ] Add fault-injection tests.
- [ ] Add out-of-memory tests.
- [ ] Add invalid-pointer tests.
- [ ] Add malformed-device-response tests.

## QEMU tests

- [ ] Boot test.
- [ ] Memory test.
- [ ] Interrupt test.
- [ ] Keyboard test.
- [ ] Process test.
- [ ] Syscall test.
- [ ] Filesystem test.
- [ ] Pipe test.
- [ ] Shell test.
- [ ] Network test.
- [ ] Package installation test.
- [ ] Shutdown test.
- [ ] Reboot test.
- [ ] Multi-CPU test.
- [ ] Large-memory test.
- [ ] Low-memory test.

## Diagnostics

- [ ] Kernel panic report.
- [ ] Symbolized stack traces.
- [ ] Syscall tracing.
- [ ] Scheduler tracing.
- [ ] Memory allocation tracing.
- [ ] Filesystem operation tracing.
- [ ] Network packet tracing.
- [ ] Boot-time profiling.
- [ ] Per-process resource usage.
- [ ] `/proc`-like diagnostics.
- [ ] Crash dump format.
- [ ] Offline crash-dump reader.
- [ ] Log levels configurable at boot.

## Security testing

- [ ] Test user/kernel isolation.
- [ ] Test executable permission checks.
- [ ] Test file permission checks.
- [ ] Test path traversal.
- [ ] Test symlink races where applicable.
- [ ] Test malformed ELF files.
- [ ] Test malformed filesystem images.
- [ ] Test package signature failures.
- [ ] Test downgrade attacks in the package manager.
- [ ] Test service privilege separation.
- [ ] Document unsupported security guarantees.

---

# Milestone 17 — Hardware support

## Hardware targets

- [ ] QEMU x86-64.
- [ ] One Intel desktop or laptop.
- [ ] One AMD desktop or laptop.
- [ ] One machine with UEFI Secure Boot disabled.
- [ ] One machine with multiple CPU cores.
- [ ] One machine with NVMe storage.
- [ ] One machine with an Ethernet adapter.
- [ ] One machine with Wi-Fi hardware, if a driver becomes available.
- [ ] Document hardware that is known not to work.

## Drivers to consider

- [ ] NVMe.
- [ ] AHCI.
- [ ] USB xHCI.
- [ ] USB HID.
- [ ] Realtek Ethernet.
- [ ] Intel Ethernet.
- [ ] Virtio devices.
- [ ] ACPI battery.
- [ ] ACPI thermal zones.
- [ ] CPU frequency information.
- [ ] Audio through a simple supported device.
- [ ] GPU acceleration only as a separate long-term project.

---

# Stretch goals

- [ ] ARM64 port.
- [ ] RISC-V port.
- [ ] 32-bit compatibility layer.
- [ ] Containers or lightweight isolation.
- [ ] Capability-based security.
- [ ] Sandboxed applications.
- [ ] Copy-on-write filesystem snapshots.
- [ ] Encrypted filesystem.
- [ ] Verified boot.
- [ ] Secure Boot integration.
- [ ] Live system persistence.
- [ ] Distributed package build farm.
- [ ] Network boot.
- [ ] Remote installation.
- [ ] High-availability service manager.
- [ ] Virtual machine monitor.
- [ ] Native graphics API.
- [ ] 3D software renderer.
- [ ] Web browser port.
- [ ] Multiplayer game server running natively.
- [ ] POSIX compatibility test suite.
- [ ] Linux syscall compatibility layer.
- [ ] A full desktop environment.

---

# Suggested implementation order

The checkboxes above describe the complete destination. This is the practical order for implementation:

1. [ ] Repository, documentation, build scripts, cross-compiler, QEMU.
2. [ ] Bootloader, serial output, framebuffer output, kernel panic.
3. [ ] GDT, IDT, exceptions, IRQs, timers.
4. [ ] Physical memory, paging, kernel heap.
5. [ ] Kernel threads, scheduler, synchronization.
6. [ ] User mode, ELF loader, first userspace program.
7. [ ] System calls, file descriptors, initramfs.
8. [ ] VFS, `devfs`, `procfs`, `tmpfs`, native filesystem.
9. [ ] libc startup, syscall wrappers, allocator, basic utilities.
10. [ ] Shell, pipes, redirections, signals, job control.
11. [ ] Init system, users, permissions, virtual terminals.
12. [ ] Virtio block and network drivers.
13. [ ] IPv4, UDP, TCP, DHCP, DNS, sockets.
14. [ ] Package format, package manager, repository tools.
15. [ ] Self-hosting compiler and native build environment.
16. [ ] Installer, live image, release process.
17. [ ] Graphics, window system, desktop applications.
18. [ ] Hardware expansion, security hardening, portability.

## Rules for marking tasks complete

A task is complete only when:

- [ ] The implementation exists.
- [ ] The public behavior is documented.
- [ ] At least one automated test covers it.
- [ ] Failure behavior is defined.
- [ ] Debug output exists when diagnosing it would otherwise be difficult.
- [ ] It works in a clean build.
- [ ] It does not break the previous bootable checkpoint.
- [ ] The corresponding design decision is recorded when the choice is non-trivial.

## First immediate tasks

- [ ] Choose the project name and repository name.
- [ ] Create the repository.
- [ ] Keep this roadmap as the first committed file.
- [ ] Write the initial architecture decision record.
- [ ] Create the cross-compiler checker script.
- [ ] Install and verify QEMU and OVMF.
- [ ] Create an empty x86-64 kernel image.
- [ ] Boot it through the selected bootloader.
- [ ] Print `RegenOS booted` over serial.
- [ ] Commit the first bootable checkpoint.

## Long-term success condition

```bash
git clone https://example.invalid/regenos
cd regenos
make toolchain
make image
make run
```

The result should boot into a native shell, run native programs, access files, communicate over a network, install packages, build software, and eventually rebuild itself.
