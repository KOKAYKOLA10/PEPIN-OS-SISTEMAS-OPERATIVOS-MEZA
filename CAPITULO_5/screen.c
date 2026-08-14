/* CAPITULO_5/screen.c */

#include "types.h"

#define RAMSCREEN 0xB8000
#define SIZESCREEN 0xFA0
#define SCREENLIM 0xB8FA0

char kX = 0;
char kY = 17;
char kattr = 0x0E;

void scrollup(unsigned int n)
{
	unsigned char *video, *tmp;
	for (video = (unsigned char *) RAMSCREEN;
	     video < (unsigned char *) SCREENLIM; video += 2) {
		tmp = (unsigned char *) (video + n * 160);
		if (tmp < (unsigned char *) SCREENLIM) {
			*video = *tmp;
			*(video + 1) = *(tmp + 1);
		} else {
			*video = 0;
			*(video + 1) = 0x07;
		}
	}
	kY -= n;
	if (kY < 0)
		kY = 0;
}

void putcar(uchar c)
{
	unsigned char *video;
	if (c == 10) { kX = 0; kY++; }
	else if (c == 9) { kX = kX + 8 - (kX % 8); }
	else if (c == 13) { kX = 0; }
	else {
		video = (unsigned char *) (RAMSCREEN + 2 * kX + 160 * kY);
		*video = c;
		*(video + 1) = kattr;
		kX++;
		if (kX > 79) { kX = 0; kY++; }
	}
	if (kY > 24)
		scrollup(kY - 24);
}

void print(char *string)
{
	while (*string != 0) {
		putcar(*string);
		string++;
	}
}
