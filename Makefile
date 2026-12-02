CC := gcc
LD := ld
BUILD := build
CFLAGS := -m32 -std=gnu11 -O2 -Wall -Wextra -Werror -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-builtin -fno-asynchronous-unwind-tables -mno-mmx -mno-sse -mno-sse2 -I kernel/include
ASFLAGS := -m32 -ffreestanding -fno-pic -fno-pie
LDFLAGS := -m elf_i386 -nostdlib -static -z max-page-size=0x1000 -T linker.ld
C_SOURCES := $(wildcard kernel/src/*.c)
ASM_SOURCES := $(wildcard kernel/arch/x86/*.S)
OBJECTS := $(patsubst kernel/src/%.c,$(BUILD)/%.o,$(C_SOURCES)) $(patsubst kernel/arch/x86/%.S,$(BUILD)/asm_%.o,$(ASM_SOURCES))
.PHONY: all clean check iso
all: $(BUILD)/nova.elf
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/%.o: kernel/src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/asm_%.o: kernel/arch/x86/%.S | $(BUILD)
	$(CC) $(ASFLAGS) -c $< -o $@
$(BUILD)/nova.elf: $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)
check: $(BUILD)/nova.elf
	@readelf -h $< | grep -q 'ELF32'
	@readelf -h $< | grep -q 'Intel 80386'
	@nm $< | grep -q ' T _start$$'
	@nm $< | grep -q ' T kernel_main$$'
	@nm $< | grep -q ' T interrupts_init$$'
	@python3 tools/check_multiboot2.py $<
	@echo 'Static checks passed: ELF32 i386 and Multiboot2 header.'
iso: check
	@command -v grub-mkrescue >/dev/null || (echo 'Install grub-pc-bin grub-common xorriso'; exit 1)
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/nova.elf $(BUILD)/iso/boot/nova.elf
	cp boot/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(BUILD)/nova-ia32.iso $(BUILD)/iso
clean:
	rm -rf $(BUILD)
