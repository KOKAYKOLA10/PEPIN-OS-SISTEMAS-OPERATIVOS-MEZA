/* CAPITULO_19/kern/screen.h */

#ifndef __SCREEN_H__
#define __SCREEN_H__

#include "io.h"
#include "types.h"

#ifdef __SCREEN__

#define RAMSCREEN  0xB8000
#define SIZESCREEN 0xFA0
#define SCREENLIM  0xB8FA0

char kX = 0;
char kY = 8;
char kattr = 0x07;

#else

extern char kX;
extern char kY;
extern char kattr;

#endif

void scrollup(unsigned int n);

void putcar(uchar c);

void move_cursor(u8 x, u8 y);

void show_cursor(void);

void hide_cursor(void);

#endif
