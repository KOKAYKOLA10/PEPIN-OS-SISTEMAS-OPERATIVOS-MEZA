/* CAPITULO_24/kern/syscalls/sys_exit.c */

#include "types.h"
#include "list.h"
#include "lib.h"
#include "io.h"
#include "process.h"
#include "kmalloc.h"
#include "mm.h"
#include "schedule.h"
#include "file.h"

void sys_exit(int status)
{
	u16 kss;
	u32 kesp;
	struct list_head *p, *n;
	struct page *pg;
	struct open_file *fd, *fdn;
	static char *kstack_addr;
	static struct page_directory *proc_pd;

n_proc--;
	current->state = 0;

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

kfree(current->console);
	current->console = 0;

proc_pd = current->pd;
	kstack_addr = (char *) (((u32) current->kstack.esp0) & 0xFFFFF000);

kss = p_list[0].regs.ss;
	kesp = p_list[0].regs.esp;
	asm("mov %0, %%ss; mov %1, %%esp; mov %1, %%ebp;"::"m"(kss), "m"(kesp));
	release_page_from_heap(kstack_addr);

asm("mov %0, %%eax; mov %%eax, %%cr3"::"m"(pd0));
	pd_destroy(proc_pd);

	switch_to_task(0, KERNELMODE);
}
