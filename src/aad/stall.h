#ifndef AAD_STALL_H
#define AAD_STALL_H

enum { STALL_MAIN, STALL_HMI, STALL_EXIT, STALL_SLOTS };

struct stall_mark {
	const char *volatile step;
	volatile int busy;
	volatile unsigned seq;
};

extern struct stall_mark stall_marks[STALL_SLOTS];
extern volatile int stall_trail_tid;
extern volatile unsigned stall_trail_seq;
extern volatile unsigned stall_ends;

static inline void stall_step(int slot, const char *step, int busy)
{
	stall_marks[slot].step = step;
	stall_marks[slot].busy = busy;
	stall_marks[slot].seq++;
}

static inline void stall_trail(int tid)
{
	stall_trail_tid = tid;
	stall_trail_seq++;
}

void stall_start(void);

#endif
