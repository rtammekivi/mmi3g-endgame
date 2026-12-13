#include "resample.h"

#include <string.h>

void resample_init(struct resample *r, int in_rate, int out_rate, int voices)
{
	memset(r, 0, sizeof(*r));
	r->in_rate = in_rate;
	r->out_rate = out_rate;
	r->voices = voices > 8 ? 8 : voices;
	r->step = (uint32_t)(((uint64_t)in_rate << 16) / out_rate);
}

size_t resample_max_out(const struct resample *r, size_t frames)
{
	return (size_t)(((uint64_t)frames << 16) / r->step) + 2;
}

size_t resample_run(struct resample *r, const int16_t *in, size_t frames, int16_t *out)
{
	size_t n = 0;
	int v;

	if (!frames)
		return 0;
	if (r->in_rate == r->out_rate) {
		memcpy(out, in, frames * r->voices * 2);
		return frames;
	}
	while ((r->pos >> 16) < frames) {
		uint32_t i = r->pos >> 16;
		int32_t frac = (int32_t)(r->pos & 0xffff);

		for (v = 0; v < r->voices; v++) {
			int32_t a = i ? in[(i - 1) * r->voices + v] : r->last[v];
			int32_t b = in[i * r->voices + v];

			out[n * r->voices + v] = (int16_t)(a + (((b - a) * (frac >> 1)) >> 15));
		}
		n++;
		r->pos += r->step;
	}
	r->pos -= (uint32_t)frames << 16;
	for (v = 0; v < r->voices; v++)
		r->last[v] = in[(frames - 1) * r->voices + v];
	return n;
}
