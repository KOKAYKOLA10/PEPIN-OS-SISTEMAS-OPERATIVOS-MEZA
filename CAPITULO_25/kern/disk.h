/* CAPITULO_25/kern/disk.h */

int bl_read(int, int, int, char *);
int bl_write(int, int, int, char *);

int disk_read(int, int, char *, int);
