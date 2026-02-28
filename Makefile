# ============================================================================
# MelhorzynSystem - Makefile
# Build system for the MelhorzynSystem kernel
# ============================================================================

# Tools (cross-compiler - install i686-elf toolchain)
CC      = i686-elf-gcc
AS      = nasm
LD      = i686-elf-gcc
OBJCOPY = i686-elf-objcopy

# If cross-compiler not found, try system gcc with -m32
CC_CHECK := $(shell which i686-elf-gcc 2>/dev/null)
ifndef CC_CHECK
    CC      = gcc
    LD      = ld
    OBJCOPY = objcopy
    EXTRA_CFLAGS = -m32 -fno-pie -fno-PIC
    EXTRA_LDFLAGS =
    LIBGCC := $(shell gcc -m32 -print-libgcc-file-name 2>/dev/null)
    USE_LD_DIRECT = 1
endif

# Directories
SRC_DIR     = src
BUILD_DIR   = build
ISO_DIR     = iso
INCLUDE_DIR = include

# Output
KERNEL_BIN  = $(BUILD_DIR)/melhorzynsystem.bin
ISO_FILE    = $(BUILD_DIR)/melhorzynsystem.iso

# Compiler flags
CFLAGS = -std=gnu99 \
         -ffreestanding \
         -O2 \
         -Wall \
         -Wextra \
         -Werror \
         -fno-exceptions \
         -fno-stack-protector \
         -fno-builtin \
         -nostdlib \
         -nostdinc \
         -I$(INCLUDE_DIR) \
         -I$(SRC_DIR) \
         $(EXTRA_CFLAGS)

# Linker flags (for i686-elf-gcc)
LDFLAGS = -T linker.ld \
          -ffreestanding \
          -Wl,--build-id=none \
          -O2 \
          -nostdlib \
          -lgcc \
          $(EXTRA_LDFLAGS)

# Linker flags for direct ld usage (system toolchain)
LDFLAGS_DIRECT = -T linker.ld \
                 -m elf_i386 \
                 --build-id=none \
                 -z noexecstack

# Assembler flags
ASFLAGS = -f elf32

# Source files
ASM_SOURCES = $(SRC_DIR)/boot/boot.asm \
              $(SRC_DIR)/boot/gdt.asm \
              $(SRC_DIR)/boot/idt_asm.asm

C_SOURCES = $(SRC_DIR)/kernel/kernel.c \
            $(SRC_DIR)/kernel/vga.c \
            $(SRC_DIR)/kernel/idt.c \
            $(SRC_DIR)/kernel/keyboard.c \
            $(SRC_DIR)/kernel/timer.c \
            $(SRC_DIR)/kernel/memory.c \
            $(SRC_DIR)/kernel/string.c \
            $(SRC_DIR)/fs/vfs.c \
            $(SRC_DIR)/shell/shell.c \
            $(SRC_DIR)/shell/commands.c

# Object files
ASM_OBJECTS = $(patsubst $(SRC_DIR)/%.asm, $(BUILD_DIR)/%.o, $(ASM_SOURCES))
C_OBJECTS   = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(C_SOURCES))
OBJECTS     = $(ASM_OBJECTS) $(C_OBJECTS)

# ============================================================================
# Targets
# ============================================================================

.PHONY: all clean run debug iso dirs

all: dirs $(KERNEL_BIN)
	@echo ""
	@echo "  ╔═══════════════════════════════════════════╗"
	@echo "  ║  MelhorzynSystem built successfully!      ║"
	@echo "  ║  Binary: $(KERNEL_BIN)                    ║"
	@echo "  ╚═══════════════════════════════════════════╝"
	@echo ""

# Create build directories
dirs:
	@mkdir -p $(BUILD_DIR)/boot
	@mkdir -p $(BUILD_DIR)/kernel
	@mkdir -p $(BUILD_DIR)/fs
	@mkdir -p $(BUILD_DIR)/shell

# Link kernel
$(KERNEL_BIN): $(OBJECTS)
	@echo "[LINK]  $@"
ifdef USE_LD_DIRECT
	@$(LD) $(LDFLAGS_DIRECT) -o $@ $^ $(LIBGCC)
else
	@$(LD) $(LDFLAGS) -o $@ $^
endif

# Compile Assembly files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@echo "[ASM]   $<"
	@mkdir -p $(dir $@)
	@$(AS) $(ASFLAGS) -o $@ $<

# Compile C files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "[CC]    $<"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

# Create bootable ISO
iso: all
	@echo "[ISO]   Creating bootable ISO..."
	@mkdir -p $(ISO_DIR)/boot/grub
	@cp $(KERNEL_BIN) $(ISO_DIR)/boot/melhorzynsystem.bin
	@cp grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	@grub-mkrescue -o $(ISO_FILE) $(ISO_DIR) 2>/dev/null
	@echo "[ISO]   $(ISO_FILE) created"

# Run in QEMU
run: all
	@echo "[QEMU]  Starting MelhorzynSystem..."
	@qemu-system-i386 \
		-kernel $(KERNEL_BIN) \
		-m 64M \
		-vga std \
		-serial stdio \
		-no-reboot \
		-no-shutdown

# Run ISO in QEMU
run-iso: iso
	@echo "[QEMU]  Starting MelhorzynSystem (ISO)..."
	@qemu-system-i386 \
		-cdrom $(ISO_FILE) \
		-m 64M \
		-vga std \
		-serial stdio \
		-no-reboot

# Debug with GDB
debug: all
	@echo "[DEBUG] Starting with GDB server on :1234..."
	@qemu-system-i386 \
		-kernel $(KERNEL_BIN) \
		-m 64M \
		-vga std \
		-serial stdio \
		-no-reboot \
		-s -S &
	@echo "Connect GDB with: target remote :1234"

# Clean build artifacts
clean:
	@echo "[CLEAN] Removing build artifacts..."
	@rm -rf $(BUILD_DIR) $(ISO_DIR)
	@echo "[CLEAN] Done."

# Show help
help:
	@echo ""
	@echo "  MelhorzynSystem Build System"
	@echo "  ═══════════════════════════"
	@echo ""
	@echo "  make          - Build the kernel"
	@echo "  make run      - Build and run in QEMU"
	@echo "  make iso      - Create bootable ISO"
	@echo "  make run-iso  - Build ISO and run in QEMU"
	@echo "  make debug    - Run with GDB debugging"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make help     - Show this help"
	@echo ""
