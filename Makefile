CC := clang
AS := as
LD := ld
GRUB_MKRESCUE := grub-mkrescue
QEMU := qemu-system-i386

KERNEL := RegenOS
ISO := RegenOS.iso
ISO_ROOT := isodir
OBJ_DIR := obj

CFLAGS := --target=i686-elf -std=gnu99 -ffreestanding -O0 \
	-Wall -Wextra -mno-sse -mno-sse2 -mno-mmx -MMD -MP
ASFLAGS := --32
LDFLAGS := -m elf_i386 -T linker.ld

OBJECTS := $(OBJ_DIR)/boot.o $(OBJ_DIR)/main.o

.PHONY: all iso run run-kernel check clean

all: $(ISO)

iso: $(ISO)

$(OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/boot.o: src/boot.s | $(OBJ_DIR)
	$(AS) $(ASFLAGS) $< -o $@

$(OBJ_DIR)/main.o: src/main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

$(ISO): $(KERNEL) grub.cfg
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(KERNEL) $(ISO_ROOT)/boot/$(KERNEL)
	cp grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $@ $(ISO_ROOT)

run: $(ISO)
	$(QEMU) -cdrom $(ISO)

# Faster development boot that does not create an ISO or show the GRUB menu.
run-kernel: $(KERNEL)
	$(QEMU) -kernel $(KERNEL)

check: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL)
	@echo "$(KERNEL) is a valid Multiboot kernel"

clean:
	rm -rf $(OBJ_DIR) $(ISO_ROOT) $(KERNEL) $(ISO)

re: clean all

-include $(OBJ_DIR)/main.d
