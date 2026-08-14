; CAPITULO_25/kern/sigend.asm

[BITS 32]

sigend:
	mov eax, 14
	int 0x30
