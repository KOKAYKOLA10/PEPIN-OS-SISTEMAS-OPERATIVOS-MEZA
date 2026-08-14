/* CAPITULO_24/kern/syscalls/sys_console_read.c */

#include "types.h"
#include "lib.h"
#include "process.h"
#include "console.h"

int sys_console_read(char *ubuf)
{
		if (!current->console->term) {
			printk("DEBUG: sys_console_read(): process without term\n");
			return -1;
		}

while (current_term->pread);

		current->console->term->pread = current;
		current->console->inlock = 1;

while (current->console->inlock == 1);

		strcpy(ubuf, current->console->inb);

		return strlen(ubuf);
}
