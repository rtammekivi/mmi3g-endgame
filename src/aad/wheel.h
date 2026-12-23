#ifndef AA_WHEEL_H
#define AA_WHEEL_H

#include <stdint.h>

#define WHEEL_RING 45
#define WHEEL_UM_MIN 2000
#define WHEEL_UM_MAX 200000

struct wheel {
	uint16_t count[4];
	uint16_t ts;
	unsigned mask;
	unsigned n;
	uint32_t ms[WHEEL_RING];
	uint32_t ticks[WHEEL_RING];
	int rolling;
	int um;
	int cal_n;
	int cal_um;
	int pos_mms;
};

void wheel_add(struct wheel *w, unsigned mask, const uint16_t count[4], uint16_t ts);
int wheel_speed(const struct wheel *w);
int wheel_calibrate(struct wheel *w, int pos_mms);

#endif
