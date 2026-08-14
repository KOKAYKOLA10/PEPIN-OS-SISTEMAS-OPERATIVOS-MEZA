/* CAPITULO_25/kern/syscalls/sys_wait.c */

#include "list.h"
#include "lib.h"
#include "io.h"
#include "process.h"
#include "signal.h"

int sys_wait(int* status)
{
	int pid;
	struct list_head *p, *n;
	struct process *children;

while (0 == is_signal(current->signal, SIGCHLD))
		;

	printk("DEBUG: sys_wait(): el proceso [%d] tiene hijos terminados\n", current->pid);

	cli;

list_for_each_safe(p, n, &current->child) {
		children = list_entry(p, struct process, sibling);
		if (children->state == -1) {
			pid = children->pid;
			*status = children->status;
			children->state = 0;
			list_del(p);
			clear_signal(&current->signal, SIGCHLD);
			break;
		}
	}

	sti;

	return pid;
}
