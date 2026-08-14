; CAPITULO_3/bootsect.asm

%define BASE   0x100
%define KSIZE  1

[BITS 16]
[ORG 0x0]

jmp start
%include "UTIL.INC"
start:

mov ax, 0x07C0
    mov ds, ax
    mov es, ax
    mov ax, 0x8000
    mov ss, ax
    mov sp, 0xf000

mov [bootdrv], dl

mov si, msgDebut
    call afficher

xor ax, ax
    int 0x13

push es
    mov ax, BASE
    mov es, ax
    mov bx, 0

    mov ah, 2
    mov al, KSIZE
    mov ch, 0
    mov cl, 2
    mov dh, 0
    mov dl, [bootdrv]
    int 0x13
    pop es

    jmp dword BASE:0

msgDebut: db "Cargando el kernel", 13, 10, 0

bootdrv: db 0

times 510-($-$$) db 144
dw 0xAA55
