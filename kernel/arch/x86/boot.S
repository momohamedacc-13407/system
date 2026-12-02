/* Multiboot2 32-bit entry point. GRUB enters protected mode with paging off. */
.section .multiboot2, "a"
.align 8
header_start:
    .long 0xe85250d6
    .long 0
    .long header_end - header_start
    .long -(0xe85250d6 + 0 + (header_end - header_start))
    /* Required end tag. */
    .short 0
    .short 0
    .long 8
header_end:

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .text
.code32
.global _start
.type _start, @function
.extern kernel_main
_start:
    cli
    movl $stack_top, %esp
    xorl %ebp, %ebp
    /* Preserve Multiboot2 registers while installing our own GDT. */
    movl %eax, %esi
    movl %ebx, %edi
    call gdt_install
    movl %esi, %eax
    movl %edi, %ebx
    /* cdecl: push second argument first, then first argument. */
    pushl %ebx
    pushl %eax
    call kernel_main
1:  cli
    hlt
    jmp 1b
.size _start, . - _start

/* Install flat 32-bit kernel code/data segments before loading the IDT. */
.global gdt_install
.type gdt_install, @function
gdt_install:
    lgdt gdt_descriptor
    ljmp $0x08, $gdt_reload_segments
gdt_reload_segments:
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss
    ret
.align 8
gdt:
    .quad 0x0000000000000000
    .quad 0x00CF9A000000FFFF
    .quad 0x00CF92000000FFFF
gdt_end:
gdt_descriptor:
    .word gdt_end - gdt - 1
    .long gdt
.size gdt_install, . - gdt_install
.section .note.GNU-stack,"",@progbits
