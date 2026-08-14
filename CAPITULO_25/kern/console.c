/* CAPITULO_25/kern/console.c */

#include "screen.h"
#define __CONSOLE_C__
#include "console.h"
#include "process.h"

void putc_console(char c)
{
	struct process *p;

if (!current_term || !(p = current_term->pread) || p->state<1) {
		putcar(c);
		return;
	}

	if (p->console->mode == 0) {
		putcar(c);
		p->console->inb[0] = c;
		p->console->term->pread = 0;
		p->console->inlock = 0;
	} else {
		if (c == 8) {
			if (p->console->keypos) {
				p->console->inb[p->console->keypos--] = 0;
				if (p->console->mode == 1)
					putcar(c);
			}
		}
		else if (c == 10) {
			if (p->console->mode == 1)
				putcar(c);
			p->console->inb[p->console->keypos++] = c;
			p->console->inb[p->console->keypos] = 0;
			p->console->term->pread = 0;
			p->console->inlock = 0;
			p->console->keypos = 0;
		}
		else {
			if (p->console->mode == 1)
				putcar(c);
			p->console->inb[p->console->keypos++] = c;
		}

	}
}
