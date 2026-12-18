#ifndef AAD_AVCLOCK_H
#define AAD_AVCLOCK_H

#include <stdint.h>

#define AVCLOCK_SHM "/aa_avclock"

struct avclock {
	volatile uint32_t seq;
	int32_t current;
	int32_t last_video_pts;
	uint32_t dropped;
	uint32_t ms;
	uint32_t updates;
	uint32_t in_buf;
	uint32_t cache;
	uint32_t push;
	uint32_t state;
};

struct avmeter {
	unsigned samples;
	unsigned idle;
	unsigned blocked;
	unsigned decode;
	unsigned max;
	unsigned sum_kb;
	unsigned in_buf;
	unsigned cache;
	unsigned push;
	unsigned state;
	unsigned dropped;
	int last_video_pts;
	int chan;
	unsigned core;
	unsigned longest;
	unsigned gap;
};

int avclock_start(void);
void avclock_active(int on);
void avclock_meter(struct avmeter *m);
unsigned avclock_backlog(void);
void avclock_total(int on);

#endif
