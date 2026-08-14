/* CAPITULO_23/kern/mm.c */

#include "types.h"
#include "lib.h"
#include "io.h"
#include "process.h"

#define __MM__
#include "mm.h"

#include "kmalloc.h"

char* get_page_frame(void)
{
	int byte, bit;
	int page = -1;

	for (byte = 0; byte < RAM_MAXPAGE / 8; byte++)
		if (mem_bitmap[byte] != 0xFF)
			for (bit = 0; bit < 8; bit++)
				if (!(mem_bitmap[byte] & (1 << bit))) {
					page = 8 * byte + bit;
					set_page_frame_used(page);
					return (char *) (page * PAGESIZE);
				}
	return (char *) -1;
}

struct page* get_page_from_heap(void)
{
	struct page *pg;
	struct vm_area *area;
	char *v_addr, *p_addr;

p_addr = get_page_frame();
	if (p_addr < 0) {
		printk ("PANIC: get_page_from_heap(): no page frame available. System halted !\n");
		asm("hlt");
	}

if (list_empty(&kern_free_vm)) {
		printk ("PANIC: get_page_from_heap(): not memory left in page heap. System halted !\n");
		asm("hlt");
	}

area = list_first_entry(&kern_free_vm, struct vm_area, list);
	v_addr = area->vm_start;

area->vm_start += PAGESIZE;
	if (area->vm_start == area->vm_end) {
		list_del(&area->list);
		kfree(area);
	}

pd0_add_page(v_addr, p_addr, 0);

pg = (struct page*) kmalloc(sizeof(struct page));
	pg->v_addr = v_addr;
	pg->p_addr = p_addr;
	pg->list.next = 0;
	pg->list.prev = 0;

	return pg;
}

int release_page_from_heap(char *v_addr)
{
	struct vm_area *next_area, *prev_area, *new_area;
	char *p_addr;

p_addr = get_p_addr(v_addr);
	if (p_addr) {
		release_page_frame(p_addr);
	}
	else {
		printk("WARNING: release_page_from_heap(): no page frame associated with v_addr %x\n", v_addr);
		return 1;
	}

pd_remove_page(v_addr);

list_for_each_entry(next_area, &kern_free_vm, list) {
		if (next_area->vm_start > v_addr)
			break;
	}

	prev_area = list_entry(next_area->list.prev, struct vm_area, list);

	if (prev_area->vm_end == v_addr) {
		prev_area->vm_end += PAGESIZE;
		if (prev_area->vm_end == next_area->vm_start) {
			prev_area->vm_end = next_area->vm_end;
			list_del(&next_area->list);
			kfree(next_area);
		}
	}
	else if (next_area->vm_start == v_addr + PAGESIZE) {
		next_area->vm_start = v_addr;
	}
	else if (next_area->vm_start > v_addr + PAGESIZE) {
		new_area = (struct vm_area*) kmalloc(sizeof(struct vm_area));
		new_area->vm_start = v_addr;
		new_area->vm_end = v_addr + PAGESIZE;
		list_add(&new_area->list, &prev_area->list);
	}
	else {
		printk ("PANIC: release_page_from_heap(): corrupted linked list. System halted !\n");
		asm("hlt");
	}

	return 0;
}

void init_mm(u32 high_mem)
{
	int pg, pg_limit;
	unsigned long i;
	struct vm_area *p;

pg_limit = (high_mem * 1024) / PAGESIZE;

for (pg = 0; pg < pg_limit / 8; pg++)
		mem_bitmap[pg] = 0;

	for (pg = pg_limit / 8; pg < RAM_MAXPAGE / 8; pg++)
		mem_bitmap[pg] = 0xFF;

for (pg = PAGE(0x0); pg < PAGE((u32) pg1_end); pg++) {
		set_page_frame_used(pg);
	}

pd0[0] = ((u32) pg0 | (PG_PRESENT | PG_WRITE | PG_4MB));
	pd0[1] = ((u32) pg1 | (PG_PRESENT | PG_WRITE | PG_4MB));
	for (i = 2; i < 1023; i++) {
		pd0[i] =
		    ((u32) pg1 + PAGESIZE * i) | (PG_PRESENT | PG_WRITE);

char *page_table = (char *) ((u32) pg1 + PAGESIZE * i);
		unsigned int j;
		for (j = 0; j < PAGESIZE; j++) {
			page_table[j] = 0;
		}
	}

pd0[1023] = ((u32) pd0 | (PG_PRESENT | PG_WRITE));

asm("	mov %0, %%eax \n \
		mov %%eax, %%cr3 \n \
		mov %%cr4, %%eax \n \
		or %2, %%eax \n \
		mov %%eax, %%cr4 \n \
		mov %%cr0, %%eax \n \
		or %1, %%eax \n \
		mov %%eax, %%cr0"::"m"(pd0), "i"(PAGING_FLAG), "i"(PSE_FLAG));

kern_heap = (char *) KERN_HEAP;
	ksbrk(1);

p = (struct vm_area*) kmalloc(sizeof(struct vm_area));
	p->vm_start = (char*) KERN_PG_HEAP;
	p->vm_end = (char*) KERN_PG_HEAP_LIM;
	INIT_LIST_HEAD(&kern_free_vm);
	list_add(&p->list, &kern_free_vm);

	return;
}

struct page_directory *pd_create(void)
{
	struct page_directory *pd;
	u32 *pdir;
	int i;

pd = (struct page_directory *) kmalloc(sizeof(struct page_directory));
	pd->base = get_page_from_heap();

pdir = (u32 *) pd->base->v_addr;
	for (i = 0; i < 256; i++)
		pdir[i] = pd0[i];

for (i = 256; i < 1023; i++)
		pdir[i] = 0;

pdir[1023] = ((u32) pd->base->p_addr | (PG_PRESENT | PG_WRITE));

INIT_LIST_HEAD(&pd->pt);

	return pd;
}

int pd_destroy(struct page_directory *pd)
{
	struct page *pg;
	struct list_head *p, *n;

list_for_each_safe(p, n, &pd->pt) {
		pg = list_entry(p, struct page, list);
		release_page_from_heap(pg->v_addr);
		list_del(p);
		kfree(pg);
	}

release_page_from_heap(pd->base->v_addr);
	kfree(pd);

	return 0;
}

int pd0_add_page(char *v_addr, char *p_addr, int flags)
{
	u32 *pde;
	u32 *pte;

	if (v_addr > (char *) USER_OFFSET) {
		printk("ERROR: pd0_add_page(): %p is not in kernel space !\n", v_addr);
		return 0;
	}

pde = (u32 *) (0xFFFFF000 | (((u32) v_addr & 0xFFC00000) >> 20));
	if ((*pde & PG_PRESENT) == 0) {
		printk("PANIC: pd0_add_page(): kernel page table not found for v_addr %p. System halted !\n", v_addr);
		asm("hlt");
	}

pte = (u32 *) (0xFFC00000 | (((u32) v_addr & 0xFFFFF000) >> 10));
	*pte = ((u32) p_addr) | (PG_PRESENT | PG_WRITE | flags);

	return 0;
}

int pd_add_page(char *v_addr, char *p_addr, int flags, struct page_directory *pd)
{
	u32 *pde;
	u32 *pte;
	u32 *pt;
	struct page *pg;
	int i;

pde = (u32 *) (0xFFFFF000 | (((u32) v_addr & 0xFFC00000) >> 20));

if ((*pde & PG_PRESENT) == 0) {

pg = get_page_from_heap();

pt = (u32 *) pg->v_addr;
		for (i = 1; i < 1024; i++)
			pt[i] = 0;

*pde = (u32) pg->p_addr | (PG_PRESENT | PG_WRITE | flags);

if (pd)
			list_add(&pg->list, &pd->pt);
	}

	pte = (u32 *) (0xFFC00000 | (((u32) v_addr & 0xFFFFF000) >> 10));
	*pte = ((u32) p_addr) | (PG_PRESENT | PG_WRITE | flags);

	return 0;
}

int pd_remove_page(char *v_addr)
{
	u32 *pte;

	if (get_p_addr(v_addr)) {
		pte = (u32 *) (0xFFC00000 | (((u32) v_addr & 0xFFFFF000) >> 10));
		*pte = (*pte & (~PG_PRESENT));
		asm("invlpg %0"::"m"(v_addr));
	}

	return 0;
}

char *get_p_addr(char *v_addr)
{
	u32 *pde;
	u32 *pte;

	pde = (u32 *) (0xFFFFF000 | (((u32) v_addr & 0xFFC00000) >> 20));
	if ((*pde & PG_PRESENT)) {
		pte = (u32 *) (0xFFC00000 | (((u32) v_addr & 0xFFFFF000) >> 10));
		if ((*pte & PG_PRESENT))
			return (char *) ((*pte & 0xFFFFF000) + (VADDR_PG_OFFSET((u32) v_addr)));
	}

	return 0;
}
