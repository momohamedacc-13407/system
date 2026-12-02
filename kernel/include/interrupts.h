#ifndef NOVA_INTERRUPTS_H
#define NOVA_INTERRUPTS_H
#include <stdint.h>
void interrupts_init(void);
_Noreturn void exception_dispatch(uint32_t *frame);
#endif
