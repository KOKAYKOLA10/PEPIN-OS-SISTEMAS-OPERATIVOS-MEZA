/* CAPITULO_19/kern/schedule.h */

#ifndef __SCHEDULE_H__
#define __SCHEDULE_H__

void schedule(void);

void switch_to_task(int pid, int mode);

#endif
