/* CAPITULO_25/kern/syscalls/sys_exec.c */

#include "types.h"
#include "list.h"
#include "io.h"
#include "lib.h"
#include "file.h"
#include "process.h"
#include "mm.h"

int sys_exec(char *path, char **argv)
{
	char **ap;
	int argc, pid;
	struct file *fp;

	if (!(fp = path_to_file(path))) {
		printk("DEBUG: sys_exec(): %s: comando no encontrado\n", path);
		return -1;
	}

	if (!fp->inode)
		fp->inode = ext2_read_inode(fp->disk, fp->inum);

ap = argv;
	argc = 0;
	while (*ap++)
		argc++;
	printk("%d arg, argv[0]=%s\n", argc, (argc&&argv&&argv[0])?argv[0]:"(null)");	cli;
	pid = load_task(fp->disk, fp->inode, argc, argv);
	sti;

return pid;
}
