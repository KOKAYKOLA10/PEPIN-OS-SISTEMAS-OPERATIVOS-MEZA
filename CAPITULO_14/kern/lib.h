/* CAPITULO_14/kern/lib.h */

void *memcpy(char *dst, char *src, int n);
int strlen(char *s);
void itoa(char *buf, unsigned long int n, int base);
void printk(char *fmt, ...);
