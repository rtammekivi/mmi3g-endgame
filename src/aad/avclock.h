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
};

int avclock_start(void);

#endif
