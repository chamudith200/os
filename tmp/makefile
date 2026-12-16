ASM = nasm
CC = gcc
LD = ld

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib -masm=intel -Wall -Wextra
LDFLAGS = -m elf_i386 -T src/kernel/linker.ld

BIN_DIR = bin
OS_IMG = $(BIN_DIR)/os.img
BOOT_BIN = $(BIN_DIR)/boot.bin
KERNEL_BIN = $(BIN_DIR)/kernel.bin

all: $(OS_IMG)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# 1. Assemble 2-sector bootloader (1024 bytes)
$(BOOT_BIN): src/boot/boot.asm | $(BIN_DIR)
	$(ASM) -f bin $< -o $@

# 2. Assemble kernel entry & compile C kernel
$(BIN_DIR)/kernel_entry.o: src/kernel/kernel_entry.asm | $(BIN_DIR)
	$(ASM) -f elf32 $< -o $@

$(BIN_DIR)/kernel.o: src/kernel/kernel.c lib/vga.h lib/types.h lib/string.h | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/vga.o: src/kernel/vga.c lib/vga.h lib/types.h | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/string.o: src/kernel/string.c lib/string.h lib/types.h | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 3. Link kernel as flat binary at 0x10000
$(KERNEL_BIN): $(BIN_DIR)/kernel_entry.o $(BIN_DIR)/kernel.o $(BIN_DIR)/vga.o $(BIN_DIR)/string.o src/kernel/linker.ld
	$(LD) $(LDFLAGS) $(BIN_DIR)/kernel_entry.o $(BIN_DIR)/kernel.o $(BIN_DIR)/vga.o  $(BIN_DIR)/string.o -o $@

# 4. Build final disk image padded to 65 sectors (2 boot + 63 kernel = 33280 bytes)
$(OS_IMG): $(BOOT_BIN) $(KERNEL_BIN)
	cat $(BOOT_BIN) $(KERNEL_BIN) > $(OS_IMG)
	truncate -s 33280 $(OS_IMG)

run: $(OS_IMG)
	qemu-system-x86_64 -drive format=raw,file=$(OS_IMG)

clean:
	rm -rf $(BIN_DIR)

.PHONY: all run clean
