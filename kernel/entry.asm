; Geert - kernel-instappunt
[bits 32]
section .text
global _start
extern kernel_main
extern __bss_start
extern __bss_end

_start:
    ; BSS leegmaken (variabelen zonder beginwaarde op 0)
    mov edi, __bss_start
    mov ecx, __bss_end
    sub ecx, edi
    shr ecx, 2
    xor eax, eax
    cld
    rep stosd
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang
