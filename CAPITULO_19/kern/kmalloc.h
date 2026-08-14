/* CAPITULO_19/kern/kmalloc.h */

#ifndef __KMALLOC_H__
#define __KMALLOC_H__

#include "types.h"

#define KMALLOC_MINSIZE		16

struct kmalloc_header {
	unsigned long size:31;
	unsigned long used:1;
} __attribute__ ((packed));

void *ksbrk(int size);

void *kmalloc(unsigned long size);

void kfree(void *ptr);

#endif
