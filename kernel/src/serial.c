#include "serial.h"
#define COM1 0x3F8u
static inline void outb(uint16_t port, uint8_t value) { __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port)); }
static inline uint8_t inb(uint16_t port) { uint8_t value; __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port)); return value; }
void serial_init(void) {
    outb(COM1 + 1, 0x00); outb(COM1 + 3, 0x80); outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00); outb(COM1 + 3, 0x03); outb(COM1 + 2, 0xC7); outb(COM1 + 4, 0x03);
}
void serial_write_char(char c) { while ((inb(COM1 + 5) & 0x20u) == 0) { } outb(COM1, (uint8_t)c); }
void serial_write(const char *s) { if (!s) return; while (*s) { if (*s == '\n') serial_write_char('\r'); serial_write_char(*s++); } }
void serial_write_hex(uint32_t value) { static const char d[]="0123456789ABCDEF"; serial_write("0x"); for (int i=28;i>=0;i-=4) serial_write_char(d[(value>>i)&15]); }
void serial_write_dec(uint32_t value) { char b[10]; unsigned n=0; if (!value) { serial_write_char('0'); return; } while(value && n<sizeof b) { b[n++]=(char)('0'+value%10); value/=10; } while(n) serial_write_char(b[--n]); }
