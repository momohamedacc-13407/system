#include <stdint.h>
#include "interrupts.h"
#include "serial.h"
#define IDT_COUNT 256
#define IDT_FLAGS 0x8E
struct __attribute__((packed)) idt_entry { uint16_t low, selector; uint8_t zero, flags; uint16_t high; };
struct __attribute__((packed)) idtr { uint16_t limit; uint32_t base; };
struct __attribute__((packed)) frame {
    uint32_t edi, esi, ebp, esp_saved, ebx, edx, ecx, eax;
    uint32_t gs, fs, es, ds;
    uint32_t vector, error, eip, cs, eflags;
};
static struct idt_entry idt[IDT_COUNT] __attribute__((aligned(16)));
extern uint32_t isr_stub_table[32];
static void set_gate(uint8_t v, uint32_t fn) {
    idt[v].low=(uint16_t)fn; idt[v].selector=0x08; idt[v].zero=0;
    idt[v].flags=IDT_FLAGS; idt[v].high=(uint16_t)(fn>>16);
}
void interrupts_init(void) {
    for (unsigned i=0;i<IDT_COUNT;i++) { idt[i].low=0; idt[i].selector=0; idt[i].zero=0; idt[i].flags=0; idt[i].high=0; }
    for (uint8_t i=0;i<32;i++) set_gate(i,isr_stub_table[i]);
    struct idtr p={(uint16_t)(sizeof idt-1),(uint32_t)(uintptr_t)idt};
    __asm__ volatile ("lidt %0" : : "m"(p));
    serial_write("[OK] IDT loaded; CPU exceptions 0-31 installed\n");
}
static const char *names[32]={"Division Error","Debug","NMI","Breakpoint","Overflow","Bound Range","Invalid Opcode","Device Not Available","Double Fault","Coprocessor Segment Overrun","Invalid TSS","Segment Not Present","Stack Fault","General Protection Fault","Page Fault","Reserved","x87 FP","Alignment Check","Machine Check","SIMD FP","Virtualization","Control Protection","Reserved","Reserved","Reserved","Reserved","Reserved","Reserved","Hypervisor Injection","VMM Communication","Security Exception","Reserved"};
_Noreturn void exception_dispatch(uint32_t *raw) {
    const struct frame *f=(const struct frame *)raw;
    serial_write("\n[NOVA PANIC] CPU exception: ");
    serial_write(f->vector<32?names[f->vector]:"Unknown");
    serial_write("\nvector="); serial_write_dec(f->vector);
    serial_write(" error="); serial_write_hex(f->error);
    serial_write(" eip="); serial_write_hex(f->eip);
    serial_write("\nSystem halted.\n");
    for (;;) __asm__ volatile ("cli; hlt");
}
