/* CAPITULO_25/kern/file.c */

#include "lib.h"
#include "list.h"
#include "kmalloc.h"
#define __FILE_C__
#include "file.h"
#include "process.h"

struct file *init_root(struct disk *disk)
{
	struct file *fp;

	fp = (struct file *) kmalloc(sizeof(struct file));

	fp->name = (char *) kmalloc(sizeof("/"));
	strcpy(fp->name, "/");

	fp->disk = disk;
	fp->inum = EXT2_INUM_ROOT;
	fp->inode = ext2_read_inode(disk, fp->inum);
	fp->mmap = 0;
	fp->parent = fp;

	INIT_LIST_HEAD(&fp->leaf);
	get_dir_entries(fp);

	INIT_LIST_HEAD(&fp->sibling);

	return fp;
}

int is_directory(struct file *fp)
{
	if (!fp->inode)
		fp->inode = ext2_read_inode(fp->disk, fp->inum);

	return (fp->inode->i_mode & EXT2_S_IFDIR) ? 1 : 0;
}

struct file *is_cached_leaf(struct file *dir, char *filename)
{
	struct file *leaf;

list_for_each_entry(leaf, &dir->leaf, sibling){
		if (strcmp(leaf->name, filename) == 0)
			return leaf;
	}

	return (struct file *) 0;
}

int get_dir_entries(struct file *dir)
{
	struct directory_entry *dentry;
	struct file *leaf;
	u32 dsize;
	char *filename;
	int f_toclose;

if (!dir->inode)
		dir->inode = ext2_read_inode(dir->disk, dir->inum);

if (!is_directory(dir)) {
		printk("get_dir_entries() error: %s is not a directory\n", dir->name);
		return -1;
	}

if (!dir->mmap) {
		dir->mmap = ext2_read_file(dir->disk, dir->inode);
		f_toclose = 1;
	} else {
		f_toclose = 0;
	}

dsize = dir->inode->i_size;
	dentry = (struct directory_entry *) dir->mmap;

	while (dentry->inode && dsize) {
		filename = (char *) kmalloc(dentry->name_len + 1);
		memcpy(filename, &dentry->name, dentry->name_len);
		filename[dentry->name_len] = 0;

if (strcmp(".", filename) && strcmp("..", filename)) {

			if (!(leaf = is_cached_leaf(dir, filename))) {

leaf = (struct file *) kmalloc(sizeof(struct file));
				leaf->name = (char *) kmalloc(dentry->name_len + 1);
				strcpy(leaf->name, filename);

				leaf->disk = dir->disk;
				leaf->inum = dentry->inode;
				leaf->inode = 0;
				leaf->mmap = 0;
				leaf->parent = dir;
				INIT_LIST_HEAD(&leaf->leaf);
				list_add(&leaf->sibling, &dir->leaf);
			}
		}

		kfree(filename);

dsize -= dentry->rec_len;
		dentry = (struct directory_entry *) ((char *) dentry + dentry->rec_len);
	}

	if (f_toclose == 1) {
		kfree(dir->mmap);
		dir->mmap = 0;
	}

	return 0;
}

struct file *path_to_file(char *path)
{
	char *name, *beg_p, *end_p;
	struct file *fp;

if (path[0] != '/')
		fp = current->pwd;
	 else
		fp = f_root;

beg_p = path;
	while (*beg_p == '/')
		beg_p++;
	end_p = beg_p + 1;

	while (*beg_p != 0) {

		if (!fp->inode)
			fp->inode = ext2_read_inode(fp->disk, fp->inum);

		if (!is_directory(fp))
			return (struct file *) 0;

while (*end_p != 0 && *end_p != '/')
			end_p++;
		name = (char *) kmalloc(end_p - beg_p + 1);
		memcpy(name, beg_p, end_p - beg_p);
		name[end_p - beg_p] = 0;

		if (strcmp("..", name) == 0) {
			fp = fp->parent;
		} else if (strcmp(".", name) == 0) {

		} else {
			get_dir_entries(fp);
			if (!(fp = is_cached_leaf(fp, name))) {
				kfree(name);
				return (struct file *) 0;
			}
		}

		beg_p = end_p;
		while (*beg_p == '/')
			beg_p++;
		end_p = beg_p + 1;

		kfree(name);
	}

	return fp;
}
