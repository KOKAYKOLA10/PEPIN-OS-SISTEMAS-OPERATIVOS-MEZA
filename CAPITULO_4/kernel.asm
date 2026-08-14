; CAPITULO_4/kernel.asm

[BITS 32]
[ORG 0x1000]

mov byte [0xB8A00], 'P'
    mov byte [0xB8A01], 0x7F
    mov byte [0xB8A02], 'E'
    mov byte [0xB8A03], 0x4E
    mov byte [0xB8A04], 'P'
    mov byte [0xB8A05], 0x4F
    mov byte [0xB8A06], 'I'
    mov byte [0xB8A07], 0x4E
    mov byte [0xB8A08], 'N'
    mov byte [0xB8A09], 0x4F
    mov byte [0xB8A0A], '!'
    mov byte [0xB8A0B], 0x4E

end:
    jmp end
