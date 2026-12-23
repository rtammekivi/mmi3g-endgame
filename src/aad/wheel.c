#include <stdlib.h>
#include <string.h>

#include "wheel.h"

#define GAP_MS 1000
#define TICKS_MAX 1000
#define SPEED_MS 500
#define START_MS 1000
#define START_TICKS 4
#define STOP_MS 2000
#define STEADY_MS 1000
#define CAL_MMS_MIN 8000
#define CAL_POS_STEP 300
#define CAL_SAMPLES 4

static unsigned slot(const struct wheel *w, unsigned back)
{
	return (w->n - 1 - back) % WHEEL_RING;
}

static uint32_t span(const struct wheel *w, uint32_t skip, uint32_t ms, uint32_t *ticks)
{
	unsigned have = w->n < WHEEL_RING ? w->n : WHEEL_RING, a, b;

	*ticks = 0;
	if (!have)
		return 0;
	for (a = 0; a < have - 1 && w->ms[slot(w, 0)] - w->ms[slot(w, a)] < skip; a++)
		;
	for (b = a; b < have - 1 && w->ms[slot(w, a)] - w->ms[slot(w, b)] < ms; b++)
		;
	*ticks = w->ticks[slot(w, a)] - w->ticks[slot(w, b)];
	return w->ms[slot(w, a)] - w->ms[slot(w, b)];
}

void wheel_add(struct wheel *w, unsigned mask, const uint16_t count[4], uint16_t ts)
{
	unsigned i, k = 0, wheels = 0, sum = 0, last = slot(w, 0), next = w->n % WHEEL_RING;
	uint16_t dt = ts - w->ts;
	uint32_t ticks, ms;

	mask &= 15;
	for (i = 0; i < 4; i++)
		wheels += mask >> i & 1;
	if (!wheels)
		return;
	for (k = 0; k < wheels; k++)
		sum += (uint16_t)(count[k] - w->count[k]);
	if (w->n && mask == w->mask && !dt)
		return;
	if (!w->n || mask != w->mask || dt > GAP_MS || sum > wheels * TICKS_MAX) {
		w->n = 0;
		w->ms[0] = 0;
		w->ticks[0] = 0;
		next = 0;
	} else {
		w->ms[next] = w->ms[last] + dt;
		w->ticks[next] = w->ticks[last] + sum * 4 / wheels;
	}
	memcpy(w->count, count, sizeof(w->count));
	w->mask = mask;
	w->ts = ts;
	if (++w->n >= 2 * WHEEL_RING)
		w->n -= WHEEL_RING;

	ms = span(w, 0, START_MS, &ticks);
	if (ticks >= START_TICKS * 4)
		w->rolling = 1;
	ms = span(w, 0, STOP_MS, &ticks);
	if (ms >= STOP_MS && !ticks)
		w->rolling = 0;
}

int wheel_speed(const struct wheel *w)
{
	uint32_t ticks, ms = span(w, 0, SPEED_MS, &ticks);

	if (!w->um || ms < SPEED_MS)
		return -1;
	return (int)((uint64_t)ticks * w->um / 4 / ms);
}

int wheel_calibrate(struct wheel *w, int pos_mms)
{
	int step = abs(pos_mms - w->pos_mms), um, i;
	uint32_t ticks, all, ms;

	w->pos_mms = pos_mms;
	if (pos_mms < CAL_MMS_MIN || step > CAL_POS_STEP)
		return 0;
	ms = span(w, 0, 4 * STEADY_MS, &all);
	if (ms < 4 * STEADY_MS || !all)
		return 0;
	for (i = 0; i < 4; i++) {
		span(w, i * STEADY_MS, STEADY_MS, &ticks);
		if (abs((int)(ticks * 4 - all)) > (int)all / 33)
			return 0;
	}
	um = (int)((uint64_t)pos_mms * ms * 4 / all);
	if (um < WHEEL_UM_MIN || um > WHEEL_UM_MAX)
		return 0;
	if (w->um) {
		w->um += (um - w->um) / 16;
		return 1;
	}
	if (w->cal_n && abs(um - w->cal_um / w->cal_n) > um / 20)
		w->cal_n = w->cal_um = 0;
	w->cal_um += um;
	if (++w->cal_n < CAL_SAMPLES)
		return 0;
	w->um = w->cal_um / w->cal_n;
	return 1;
}
