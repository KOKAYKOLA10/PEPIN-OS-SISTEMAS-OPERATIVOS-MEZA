/* CAPITULO_22/kern/file.c */

#include "lib.h"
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
	fp->leaf = (struct file *) get_dir_entries(fp);
	fp->next = 0;
	fp->prev = 0;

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

leaf = dir->leaf;
	while (leaf) {
		if (strcmp(leaf->name, filename) == 0)
			return leaf;
		leaf = leaf->next;
	}

	return (struct file *) 0;
}

struct file *get_dir_entries(struct file *dir)
{
	struct directory_entry *dentry;
	struct file *firstleaf, *leaf, *prevleaf;
	u32 dsize;
	char *filename;
	int f_toclose;

if (!dir->inode)
		dir->inode = ext2_read_inode(dir->disk, dir->inum);

if (!is_directory(dir)) {
		printk("get_dir_entries() error: %s is not a directory\n", dir->name);
		return (struct file *) 0;
	}

if (!dir->mmap) {
		dir->mmap = ext2_read_file(dir->disk, dir->inode);
		f_toclose = 1;
	} else {
		f_toclose = 0;
	}

dsize = dir->inode->i_size;
	dentry = (struct directory_entry *) dir->mmap;

	firstleaf = prevleaf = dir->leaf;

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
				leaf->leaf = 0;

if (prevleaf) {
					leaf->next = prevleaf->next;
					if (prevleaf->next)
						prevleaf->next->prev = leaf;
					prevleaf->next = leaf;
					leaf->prev = prevleaf;
				}
				else {
					leaf->next = 0;
					leaf->prev = 0;
					firstleaf = leaf;
				}
			}

			prevleaf = leaf;
		}

		kfree(filename);

dsize -= dentry->rec_len;
		dentry = (struct directory_entry *) ((char *) dentry + dentry->rec_len);
	}

	dir->leaf = firstleaf;

	if (f_toclose == 1) {
		kfree(dir->mmap);
		dir->mmap = 0;
	}

	return firstleaf;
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
