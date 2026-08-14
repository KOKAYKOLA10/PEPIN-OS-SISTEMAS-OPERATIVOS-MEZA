; CAPITULO_11/boot/GDT.INC

calcadr:
    xor ecx, ecx
    mov cx, ax
    shl ecx, 4
    and ebx, 0x0000FFFF
    add ecx, ebx
    ret

%macro descInit    5
    push eax

    mov eax, %1
    mov word [%5+2], ax
    shr eax, 16
    mov byte [%5+4], al
    shr eax, 8
    mov byte [%5+7], al

    mov eax, %2
    and eax, 0x000FFFFF
    mov word [%5], ax
    shr eax, 16
    mov byte [%5+6], 0
    or  [%5+6], al

    mov al, %4
    and al, 0x0F
    shl al, 4
    or [%5+6], al

    mov byte [%5+5], %3
    pop eax
%endmacro
