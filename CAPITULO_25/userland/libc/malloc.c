/* CAPITULO_25/userland/libc/malloc.c */

#include "syscalls.h"

#define __MALLOC__
#include "malloc.h"

void* malloc(unsigned long size)
{
	unsigned long realsize;
	unsigned long i;
	struct malloc_header *bl, *newbl;

	realsize = sizeof(struct malloc_header) + size;
	if ((i = realsize % MALLOC_MINSIZE)) {
		realsize = realsize - i + MALLOC_MINSIZE;
	}

if (b_heap == 0) {
		if ((b_heap = sbrk(realsize)) == (char*) -1)
			return (char*) -1;

		e_heap = b_heap + realsize;;

		bl = (struct malloc_header *) b_heap;
		bl->size = realsize;
		bl->used = 0;
	}
	else {
		bl = (struct malloc_header *) b_heap;

		while (bl->used || bl->size < realsize) {
			bl = (struct malloc_header *) ((char *) bl + bl->size);

			if (bl == (struct malloc_header *) e_heap) {
				if ((e_heap = sbrk(realsize)) < 0) {
					return (char*) -1;
				}
				else {
					bl = (struct malloc_header *) e_heap;
					bl->size = realsize;
					bl->used = 0;
					e_heap += realsize;
				}
			} else if (bl > (struct malloc_header *) e_heap) {
				return (char *) -1;
			}
		}
	}

if (bl->size - realsize < MALLOC_MINSIZE) {
		bl->used = 1;
	} else {
		newbl = (struct malloc_header *) ((char *) bl + realsize);
		newbl->size = bl->size - realsize;
		newbl->used = 0;

		bl->size = realsize;
		bl->used = 1;
	}

return (char *) bl + sizeof(struct malloc_header);
}

void free(char *v_addr)
{
	struct malloc_header *bl, *nextbl;

bl = (struct malloc_header *) (v_addr - sizeof(struct malloc_header));

while ((nextbl = (struct malloc_header *) ((char *) bl + bl->size))
             && nextbl < (struct malloc_header *) e_heap
	     && nextbl->used == 0)
			bl->size += nextbl->size;

bl->used = 0;
}
