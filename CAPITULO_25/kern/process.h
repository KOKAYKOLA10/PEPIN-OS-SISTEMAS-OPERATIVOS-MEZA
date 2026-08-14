/* CAPITULO_25/kern/process.h */

#include "types.h"
#include "list.h"
#include "ext2.h"
#include "console.h"

#define KERNELMODE	0
#define USERMODE	1

#define MAXPID	32

#ifndef __PROCESS_STRUCT__
#define __PROCESS_STRUCT__
struct process {
	int pid;

	struct {
		u32 eax, ecx, edx, ebx;
		u32 esp, ebp, esi, edi;
		u32 eip, eflags;
		u32 cs:16, ss:16, ds:16, es:16, fs:16, gs:16;
		u32 cr3;
	} regs __attribute__ ((packed));

	struct {
		u32 esp0;
		u16 ss0;
	} kstack __attribute__ ((packed));

struct page_directory *pd;

	struct list_head pglist;

	char *b_exec;
	char *e_exec;
	char *b_bss;
	char *e_bss;
	char *b_heap;
	char *e_heap;

	struct file *pwd;
	struct open_file *fd;

	struct process *parent;
	struct list_head child;
	struct list_head sibling;

	struct vconsole *console;

	u32 signal;
	void* sigfn[32];

	int status;

	int state;

} __attribute__ ((packed));
#endif

#ifdef __PLIST__

struct process p_list[MAXPID + 1];
struct process *current = 0;
int n_proc = 0;

#else

extern struct process p_list[];
extern struct process *current;
extern int n_proc;

#endif

int load_task(struct disk *, struct ext2_inode *, int, char **);
