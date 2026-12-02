#include "serial.h"
#include "panic.h"
_Noreturn void panic(const char *message) {
    __asm__ volatile ("cli");
    serial_write("\n[NOVA] KERNEL PANIC: ");
    serial_write(message ? message : "(no message)");
    serial_write("\nSystem halted.\n");
    for (;;) __asm__ volatile ("hlt");
}
