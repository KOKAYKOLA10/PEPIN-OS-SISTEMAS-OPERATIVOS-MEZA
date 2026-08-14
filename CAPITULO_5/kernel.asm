; CAPITULO_5/kernel.asm

[BITS 32]
EXTERN scrollup, print
GLOBAL _start
_start:
    mov  eax, msg
    push eax
    call print
    pop  eax
    mov  eax, msg2
    push eax
    call print
    pop  eax
    mov  eax, 2
    push eax
    call scrollup
end:
    jmp end
msg  db 'PEPIN: este es el primer mensaje desde ASM llamando a C', 10, 0
msg2 db 'PEPIN: segundo mensaje de la llamada', 10, 0
