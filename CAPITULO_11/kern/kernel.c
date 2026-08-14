/* CAPITULO_11/kern/kernel.c */

#include "types.h"
#include "lib.h"
#include "gdt.h"
#include "screen.h"
#include "io.h"
#include "idt.h"

void init_pic(void);

int main(void);

void _start(void)
{
	kY = 16;
	kattr = 0x0E;

	init_idt();
	print("kernel : idt loaded\n");

	init_pic();
	print("kernel : pic configured\n");

	init_gdt();
	print("kernel : gdt loaded\n");

	asm("	movw $0x38, %ax \n \
		ltr %ax");
	print("kernel : tr loaded\n");

	asm("   movw $0x18, %ax \n \
                movw %ax, %ss \n \
                movl $0x20000, %esp");

	main();
}

void task1(void)
{
	char *msg = (char *) 0x100;
	msg[0] = 't';
	msg[1] = 'a';
	msg[2] = 's';
	msg[3] = 'k';
	msg[4] = '1';
	msg[5] = '\n';
	msg[6] = 0;

	asm("mov %0, %%ebx; mov $0x01, %%eax; int $0x30":"=m"(msg));
	while (1);
	return;
}

int main(void)
{
	hide_cursor();

	memcpy((char*) 0x30000, &task1, 100);

	kattr = 0x47;
	print("Switching to user task (ring3 mode)\n");
	kattr = 0x07;
	asm("   cli \n \
		push $0x33 \n \
		push $0x30000 \n \
		pushfl \n \
		popl %%eax \n \
		orl $0x200, %%eax \n \
		and $0xFFFFBFFF, %%eax \n \
		push %%eax \n \
		push $0x23 \n \
		push $0x0 \n \
		movl $0x20000, %0 \n \
		movw $0x2B, %%ax \n \
		movw %%ax, %%ds \n \
		iret": "=m"(default_tss.esp0):);

	print("Critical error, halting system\n");
	asm("hlt");
}
