BITS 32
extern kmain
extern __bss_start
extern __bss_end

section .text.start progbits alloc exec nowrite align=16

global _start
_start:
    cld
    mov edi, __bss_start
    mov ecx, __bss_end
    sub ecx, edi
    xor eax, eax
    rep stosb

    call kmain
    cli

.hang:
    hlt 
    jmp .hang
