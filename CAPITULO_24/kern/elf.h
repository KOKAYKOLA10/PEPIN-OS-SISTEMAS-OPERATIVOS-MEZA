/* CAPITULO_24/kern/elf.h */

#include "types.h"
#include "list.h"
#include "mm.h"
#include "process.h"

typedef struct {
	unsigned char e_ident[16];
	u16 e_type;
	u16 e_machine;
	u32 e_version;
	u32 e_entry;
	u32 e_phoff;
	u32 e_shoff;
	u32 e_flags;
	u16 e_ehsize;

	u16 e_phentsize;
	u16 e_phnum;

	u16 e_shentsize;
	u16 e_shnum;

	u16 e_shstrndx;
} Elf32_Ehdr;

#define	EI_MAG0		0
#define	EI_MAG1		1
#define	EI_MAG2		2
#define	EI_MAG3		3
#define	EI_CLASS	4
#define	EI_DATA		5
#define	EI_VERSION	6
#define EI_PAD		7

#define	ELFMAG0		0x7f
#define	ELFMAG1		'E'
#define	ELFMAG2		'L'
#define	ELFMAG3		'F'

#define	ELFCLASSNONE	0
#define	ELFCLASS32	1
#define	ELFCLASS64	2

#define	ELFDATANONE	0
#define	ELFDATA2LSB	1
#define	ELFDATA2MSB	2

#define	EV_CURRENT	1
#define	ELFVERSION	EV_CURRENT

typedef struct {
	u32 p_type;
	u32 p_offset;
	u32 p_vaddr;
	u32 p_paddr;
	u32 p_filesz;
	u32 p_memsz;
	u32 p_flags;
	u32 p_align;
} Elf32_Phdr;

#define	PT_NULL             0
#define	PT_LOAD             1
#define	PT_DYNAMIC          2
#define	PT_INTERP           3
#define	PT_NOTE             4
#define	PT_SHLIB            5
#define	PT_PHDR             6
#define	PT_LOPROC  0x70000000
#define	PT_HIPROC  0x7fffffff

#define PF_X	0x1
#define PF_W	0x2
#define PF_R	0x4

int is_elf(char *);
u32 load_elf(char *, struct process *);
