#include <stdint.h>
#include "serial.h"
#include "interrupts.h"
#include "panic.h"
#define MULTIBOOT2_BOOTLOADER_MAGIC 0x36d76289u
void kernel_main(uint32_t magic, uint32_t mbi_address) {
    serial_init();
    serial_write("\n========================================\n");
    serial_write(" NOVA OS - IA-32 kernel initialization\n");
    serial_write("========================================\n");
    if (magic != MULTIBOOT2_BOOTLOADER_MAGIC) panic("Invalid Multiboot2 boot magic");
    serial_write("[OK] Multiboot2 boot protocol detected\n");
    serial_write("[OK] 32-bit protected mode entry\n");
    serial_write("[INFO] Multiboot information address: "); serial_write_hex(mbi_address); serial_write("\n");
    interrupts_init();
    serial_write("[OK] Phase 2 exception handlers initialized\n");
    serial_write("[INFO] External IRQs remain disabled until PIC/APIC setup\n");
    for (;;) __asm__ volatile ("cli; hlt");
}
