/* CAPITULO_25/kern/disk.c */

#include "types.h"
#include "kmalloc.h"
#include "io.h"
#include "lib.h"

int bl_common(int drive, int numblock, int count)
{

	while (inb(0x1F7) & 0x80);

outb(0x1F6, 0xE0 | (drive << 4) | ((numblock >> 24) & 0x0F));

inb(0x1F7);
	inb(0x1F7);
	inb(0x1F7);
	inb(0x1F7);

	outb(0x1F1, 0x00);
	outb(0x1F2, count);
	outb(0x1F3, (unsigned char) numblock);
	outb(0x1F4, (unsigned char) (numblock >> 8));
	outb(0x1F5, (unsigned char) (numblock >> 16));

	return 0;
}

int bl_read(int drive, int numblock, int count, char *buf)
{
	u16 tmpword;
	int s, idx;

	bl_common(drive, numblock, count);
	outb(0x1F7, 0x20);

	for (s = 0; s < count; s++) {

		while ((inb(0x1F7) & 0x88) != 0x08);

		for (idx = 0; idx < 256; idx++) {
			tmpword = inw(0x1F0);
			buf[(s * 256 + idx) * 2] = (unsigned char) tmpword;
			buf[(s * 256 + idx) * 2 + 1] = (unsigned char) (tmpword >> 8);
		}
	}

	return count;
}

int bl_write(int drive, int numblock, int count, char *buf)
{
	u16 tmp_word;
	int s, idx;

	bl_common(drive, numblock, count);
	outb(0x1F7, 0x30);

	for (s = 0; s < count; s++) {

		while ((inb(0x1F7) & 0x88) != 0x08);

		for (idx = 0; idx < 256; idx++) {
			tmp_word = (buf[(s * 256 + idx) * 2 + 1] << 8) | buf[(s * 256 + idx) * 2];
			outw(0x1F0, tmp_word);
		}
	}

	return count;
}

int disk_read(int drive, int offset, char *buf, int count)
{
	char *bl_buffer;
	int bl_begin, bl_end, blocks;

	bl_begin = offset / 512;
	bl_end = (offset + count) / 512;
	blocks = bl_end - bl_begin + 1;

	bl_buffer = (char *) kmalloc(blocks * 512);

	bl_read(drive, bl_begin, blocks, bl_buffer);
	memcpy(buf, (char *) (bl_buffer + offset % 512), count);

	kfree(bl_buffer);

	return count;
}
