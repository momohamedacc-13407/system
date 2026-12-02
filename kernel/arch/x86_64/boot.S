/* NOVA OS x86-64 entry point. Limine transfers control to this symbol. */
.section .bss
.align 16
.global boot_stack_bottom
boot_stack_bottom:
    .skip 16384
.global boot_stack_top
boot_stack_top:

.section .text
.global _start
.type _start, @function
.extern kernel_main
_start:
    cli
    /* Establish a private, 16-byte aligned kernel stack. */
    lea boot_stack_top(%rip), %rsp
    andq $-16, %rsp
    xorq %rbp, %rbp
    call kernel_main
1:
    cli
    hlt
    jmp 1b
.size _start, . - _start

.section .note.GNU-stack,"",@progbits
