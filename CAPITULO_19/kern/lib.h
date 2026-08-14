/* CAPITULO_19/kern/lib.h */

#ifndef __LIB_H__
#define __LIB_H__

void *memcpy(void *dst, void *src, int len);

int strcpy(char *dst, char *src);

int strcmp(char *cs, char *ct);

int strlen(char *s);

void itoa(char *buf, long int value, int base);

void printk(char *s, ...);

#endif
