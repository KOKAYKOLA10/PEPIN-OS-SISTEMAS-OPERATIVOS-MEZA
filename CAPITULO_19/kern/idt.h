/* CAPITULO_19/kern/idt.h */

#ifndef __IDT_H__
#define __IDT_H__

#include "mm.h"

#define INTGATE  0x8E00
#define TRAPGATE 0xEF00

struct idtdesc {
	u16 offset0_15;
	u16 select;
	u16 type;
	u16 offset16_31;
} __attribute__ ((packed));

struct idtr {
	u16 limite;
	u32 base;
} __attribute__ ((packed));

extern struct idtr kidtr;
extern struct idtdesc kidt[IDTSIZE];

void init_idt_desc(u16 select, u32 offset, u16 type, struct idtdesc *desc);

void init_idt(void);

void init_pic(void);

#endif
