/* CAPITULO_12/kern/mm.c */

#include "types.h"

#define PAGING_FLAG 0x80000000
#define PD0_ADDR    0x20000
#define PT0_ADDR    0x21000

void init_mm(void)
{
    u32 *pd0;
    u32 *pt0;
    u32 page_addr;
    int i;

pd0 = (u32 *) PD0_ADDR;

pd0[0] = PT0_ADDR;
    pd0[0] |= 3;

for (i = 1; i < 1024; i++)
        pd0[i] = 0;

pt0 = (u32 *) PT0_ADDR;
    page_addr = 0;

    for (i = 0; i < 1024; i++) {
        pt0[i] = page_addr;
        pt0[i] |= 3;
        page_addr += 4096;
    }

asm("   mov %0, %%eax    \n \
            mov %%eax, %%cr3 \n \
            mov %%cr0, %%eax \n \
            or %1, %%eax     \n \
            mov %%eax, %%cr0" :: "i"(PD0_ADDR), "i"(PAGING_FLAG));

}
