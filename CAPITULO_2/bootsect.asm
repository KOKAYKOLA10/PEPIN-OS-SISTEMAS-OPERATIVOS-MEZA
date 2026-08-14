; CAPITULO_2/bootsect.asm

[BITS 16]
[ORG 0x0]

mov ax, 0x07C0
    mov ds, ax
    mov es, ax

    mov ax, 0x8000
    mov ss, ax
    mov sp, 0xF000

mov si, msg
    call print_string

hang:
    jmp hang

msg: db "Hello, PEPIN!", 13, 10, 0

print_string:
    push ax
    push bx
.loop:
    lodsb
    cmp al, 0
    jz .done
    mov ah, 0x0E
    mov bx, 0x07
    int 0x10
    jmp .loop
.done:
    pop bx
    pop ax
    ret

times 510-($-$$) db 0
    dw 0xAA55
