/* CAPITULO_25/kern/syscalls/sys_exit.c */

#include "types.h"
#include "list.h"
#include "lib.h"
#include "io.h"
#include "process.h"
#include "kmalloc.h"
#include "mm.h"
#include "schedule.h"
#include "file.h"
#include "signal.h"

void sys_exit(int status)
{
	u16 kss;
	u32 kesp;
	struct list_head *p, *n;
	struct page *pg;
	struct open_file *fd, *fdn;
	struct process *proc;

	printk("DEBUG: el proceso [%d] termina\n", current->pid);

	n_proc--;
	current->state = -1;
	current->status = status;

list_for_each_safe(p, n, &current->pglist) {
		pg = list_entry(p, struct page, list);
		release_page_frame(pg->p_addr);
		list_del(p);
		kfree(pg);
	}

fd = current->fd;
	while (fd) {

		fd->file->opened--;
		if (fd->file->opened == 0) {
			kfree(fd->file->mmap);
			fd->file->mmap = 0;
		}

		fdn = fd->next;
		kfree(fd);
		fd = fdn;
	}

if (current->parent->state > 0)
		set_signal(&current->parent->signal, SIGCHLD);
	else
		printk("WARNING: sys_exit(): process %d without valid parent\n", current->pid);

list_for_each_safe(p, n, &current->child) {
		proc = list_entry(p, struct process, sibling);
		proc->parent = &p_list[0];
		list_del(p);
		list_add(p, &p_list[0].child);
	}

kfree(current->console);
	current->console = 0;

kss = p_list[0].regs.ss;
	kesp = p_list[0].regs.esp;
	asm("mov %0, %%ss; mov %1, %%esp;"::"m"(kss), "m"(kesp));
	release_page_from_heap((char *) ((u32) current->kstack.esp0 & 0xFFFFF000));

asm("mov %0, %%eax; mov %%eax, %%cr3"::"m"(pd0));
	pd_destroy(current->pd);

	switch_to_task(0, KERNELMODE);
}
