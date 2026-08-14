; CAPITULO_17/kern/sched.asm

global do_switch

do_switch:

mov esi, [esp]
	pop eax

push dword [esi+4]
	push dword [esi+8]
	push dword [esi+12]
	push dword [esi+16]
	push dword [esi+24]
	push dword [esi+28]
	push dword [esi+32]
	push dword [esi+48]
	push dword [esi+50]
	push dword [esi+52]
	push dword [esi+54]

mov al, 0x20
	out 0x20, al

mov eax, [esi+56]
	mov cr3, eax

pop gs
	pop fs
	pop es
	pop ds
	pop edi
	pop esi
	pop ebp
	pop ebx
	pop edx
	pop ecx
	pop eax

iret

section .note.GNU-stack noalloc noexec nowrite progbits
