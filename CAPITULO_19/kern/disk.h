/* CAPITULO_19/kern/disk.h */

#ifndef __DISK_H__
#define __DISK_H__

int bl_read(int drive, int numblock, int count, char *buf);

int bl_write(int drive, int numblock, int count, char *buf);

int disk_read(int drive, int offset, char *buf, int count);

#endif
