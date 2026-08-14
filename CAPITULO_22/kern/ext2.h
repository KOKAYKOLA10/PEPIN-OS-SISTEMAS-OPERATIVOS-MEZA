/* CAPITULO_22/kern/ext2.h */

#include "types.h"

#ifndef __EXT2__
#define __EXT2__

struct ext2_super_block {
	u32 s_inodes_count;
	u32 s_blocks_count;
	u32 s_r_blocks_count;
	u32 s_free_blocks_count;
	u32 s_free_inodes_count;
	u32 s_first_data_block;
	u32 s_log_block_size;
	u32 s_log_frag_size;
	u32 s_blocks_per_group;
	u32 s_frags_per_group;
	u32 s_inodes_per_group;
	u32 s_mtime;
	u32 s_wtime;
	u16 s_mnt_count;
	u16 s_max_mnt_count;
	u16 s_magic;
	u16 s_state;
	u16 s_errors;
	u16 s_minor_rev_level;
	u32 s_lastcheck;
	u32 s_checkinterval;
	u32 s_creator_os;
	u32 s_rev_level;
	u16 s_def_resuid;
	u16 s_def_resgid;
	u32 s_first_ino;
	u16 s_inode_size;
	u16 s_block_group_nr;
	u32 s_feature_compat;
	u32 s_feature_incompat;
	u32 s_feature_ro_compat;
	u8 s_uuid[16];
	char s_volume_name[16];
	char s_last_mounted[64];
	u32 s_algo_bitmap;
	u8 s_padding[820];
} __attribute__ ((packed));

struct partition {
	u8 bootable;
	u8 s_head;
	u16 s_sector:6;
	u16 s_cyl:10;
	u8 id;
	u8 e_head;
	u16 e_sector:6;
	u16 e_cyl:10;
	u32 s_lba;
	u32 size;
} __attribute__ ((packed));

struct disk {
	int device;
	struct partition *part;
	struct ext2_super_block *sb;
	u32 blocksize;
	u16 groups;
	struct ext2_group_desc *gd;
};

struct ext2_group_desc {
	u32 bg_block_bitmap;
	u32 bg_inode_bitmap;
	u32 bg_inode_table;
	u16 bg_free_blocks_count;
	u16 bg_free_inodes_count;
	u16 bg_used_dirs_count;
	u16 bg_pad;
	u32 bg_reserved[3];
} __attribute__ ((packed));

struct ext2_inode {
	u16 i_mode;
	u16 i_uid;
	u32 i_size;
	u32 i_atime;
	u32 i_ctime;
	u32 i_mtime;
	u32 i_dtime;
	u16 i_gid;
	u16 i_links_count;
	u32 i_blocks;
	u32 i_flags;
	u32 i_osd1;

u32 i_block[15];

	u32 i_generation;
	u32 i_file_acl;
	u32 i_dir_acl;
	u32 i_faddr;
	u8 i_osd2[12];
} __attribute__ ((packed));

struct directory_entry {
	u32 inode;
	u16 rec_len;
	u8 name_len;
	u8 file_type;
	char name;
} __attribute__ ((packed));

#define	EXT2_ERRORS_CONTINUE	1
#define	EXT2_ERRORS_RO		2
#define	EXT2_ERRORS_PANIC	3
#define	EXT2_ERRORS_DEFAULT	1

#define	EXT2_S_IFMT	0xF000
#define	EXT2_S_IFSOCK	0xC000
#define	EXT2_S_IFLNK	0xA000
#define	EXT2_S_IFREG	0x8000
#define	EXT2_S_IFBLK	0x6000
#define	EXT2_S_IFDIR	0x4000
#define	EXT2_S_IFCHR	0x2000
#define	EXT2_S_IFIFO	0x1000

#define	EXT2_S_ISUID	0x0800
#define	EXT2_S_ISGID	0x0400
#define	EXT2_S_ISVTX	0x0200
#define	EXT2_S_IRWXU	0x01C0
#define	EXT2_S_IRUSR	0x0100
#define	EXT2_S_IWUSR	0x0080
#define	EXT2_S_IXUSR	0x0040
#define	EXT2_S_IRWXG	0x0038
#define	EXT2_S_IRGRP	0x0020
#define	EXT2_S_IWGRP	0x0010
#define	EXT2_S_IXGRP	0x0008
#define	EXT2_S_IRWXO	0x0007
#define	EXT2_S_IROTH	0x0004
#define	EXT2_S_IWOTH	0x0002
#define	EXT2_S_IXOTH	0x0001

#define EXT2_INUM_ROOT	2

#endif

struct disk *ext2_get_disk_info(int, struct partition *);
struct ext2_super_block *ext2_read_sb(struct disk *, int);
struct ext2_group_desc *ext2_read_gd(struct disk *, int);

struct ext2_inode *ext2_read_inode(struct disk *, int);
char *ext2_read_file(struct disk *, struct ext2_inode *);
