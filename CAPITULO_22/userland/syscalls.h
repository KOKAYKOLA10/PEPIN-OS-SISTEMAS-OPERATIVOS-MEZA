/* CAPITULO_22/userland/syscalls.h */

void write_console(char*);
void exit(void);
int open(char*);
int read(int, char*, int);
void close(int);
