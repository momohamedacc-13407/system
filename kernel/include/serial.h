#ifndef NOVA_SERIAL_H
#define NOVA_SERIAL_H
#include <stdint.h>
void serial_init(void);
void serial_write_char(char c);
void serial_write(const char *s);
void serial_write_hex(uint32_t value);
void serial_write_dec(uint32_t value);
#endif
