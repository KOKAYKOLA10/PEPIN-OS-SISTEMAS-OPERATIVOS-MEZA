/* CAPITULO_25/kern/file.h */

#ifndef _FILE_H
#define _FILE_H
#include "ext2.h"

struct file {
	struct disk *disk;
	u32 inum;
	char *name;
	struct ext2_inode *inode;
	char *mmap;
	int opened;

	struct file *parent;
	struct list_head leaf;
	struct list_head sibling;
};

struct open_file {
	struct file *file;
	u32 ptr;
	struct open_file *next;
};

#ifdef __FILE_C__
struct file *f_root;
#else
extern struct file *f_root;
#endif

struct file *init_root(struct disk *);
int is_directory(struct file *);
struct file *is_cached_leaf(struct file *, char *);
int get_dir_entries(struct file *);
struct file *path_to_file(char *);

#endif
