ASM		:= nasm
CC		:= gcc
LD		:= ld
OBJCOPY	:= objcopy

CFLAGS	:= -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib \
		   -masm=intel -Wall -Wextra -g \
		   -Iinclude \
		   -MMD -MP

LINKER_SCRIPT	:= src/kernel/linker.ld
LDFLAGS			:= -m elf_i386 -T $(LINKER_SCRIPT)

BUILD_DIR		:= build
OBJ_DIR			:= $(BUILD_DIR)/obj

BOOT_BIN		:= $(BUILD_DIR)/boot.bin
KERNEL_ELF		:= $(BUILD_DIR)/kernel.elf
KERNEL_BIN		:= $(BUILD_DIR)/kernel.bin
OS_IMG			:= $(BUILD_DIR)/os.img

C_SRC			:= $(shell find src/kernel -name '*.c')
ASM_SRC			:= $(shell find src/kernel -name '*.asm')

OBJS			:= $(ASM_SRC:src/%.asm=$(OBJ_DIR)/%.o) \
				   $(C_SRC:src/%.c=$(OBJ_DIR)/%.o)

DEPS			:= $(C_SRC:src/%.c=$(OBJ_DIR)/%.d)

all: $(OS_IMG)

$(BOOT_BIN): src/boot/boot.asm
	@mkdir -p $(@D)
	$(ASM) -f bin $< -o $@	

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: src/%.asm
	@mkdir -p $(@D)
	$(ASM) -f elf32 $< -o $@


$(KERNEL_ELF): $(OBJS) $(LINKER_SCRIPT)
	@mkdir -p $(@D)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(KERNEL_BIN): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@

$(OS_IMG): $(BOOT_BIN) $(KERNEL_BIN)
	@if [ $$(stat -c%s $(KERNEL_BIN)) -gt 32256 ]; then echo "ERROR: kernel.bin > 63 sectors"; exit 1; fi
	cat $(BOOT_BIN) $(KERNEL_BIN) > $@
	truncate -s 33280 $@

run: $(OS_IMG)
	qemu-system-x86_64 -serial stdio -drive format=raw,file=$(OS_IMG) | tee -a serial.log

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run clean

-include $(DEPS)












