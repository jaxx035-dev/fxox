bits 32
section .multiboot
align 4
    dd0x1BADB002
    dd 0x03
    dd -(0x1BADB002)

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main

_start:
    mov esp, stack_top
    call kernel_main

.hang:
    cli
    hlt
    jmp .hang