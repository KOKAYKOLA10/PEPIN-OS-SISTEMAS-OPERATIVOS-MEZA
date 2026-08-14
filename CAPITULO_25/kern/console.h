/* CAPITULO_25/kern/console.h */

#ifndef _CONSOLE_H
#define _CONSOLE_H

#define INBUFSIZE 4096

#ifndef __CONS__
#define __CONS__
struct terminal {
	struct process *pread;
	struct process *pwrite;
};

struct vconsole {
	struct terminal *term;
	char inb[INBUFSIZE];
	int inlock;
	int keypos;
	int mode;
};
#endif

#ifdef __CONSOLE_C__
struct terminal *current_term;
#else
extern struct terminal *current_term;
#endif

void putc_console(char);

#endif
