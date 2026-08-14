; CAPITULO_11/boot/bootsect.asm

%define BASE    0x100
%define KSIZE   30

[BITS 16]
[ORG 0x0]

jmp start

%include "UTIL.INC"
%include "GDT.INC"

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

descInit 0, 0xFFFFF, 10011011b, 1101b, gdt_cs

    descInit 0, 0xFFFFF, 10010011b, 1101b, gdt_ds

mov ax, gdtend
    mov bx, gdt
    sub ax, bx
    mov word [gdtptr], ax

    xor eax, eax
    mov  ax, ds
    mov  bx, gdt
    call calcadr
    mov dword [gdtptr+2], ecx

cli
    lgdt [gdtptr]
    mov eax, cr0
    or   ax, 1
    mov cr0, eax

    jmp next
next:
    mov ax, 0x10
    mov ds, ax
    mov fs, ax
    mov gs, ax
    mov es, ax
    mov ss, ax
    mov esp, 0x9F000

jmp dword 0x8:0x1000

end:
    jmp end

msgDebut db "loading kernel", 13, 10, 0

gdt:
gdt_null:
    dw 0, 0, 0, 0
gdt_cs:
    dw 0, 0, 0, 0
gdt_ds:
    dw 0, 0, 0, 0
gdtend:

gdtptr:
    dw    0x0000
    dd    0

bootdrv: db 0

times 510-($-$$) db 144
dw 0xAA55
