#ifndef AAD_RESAMPLE_H
#define AAD_RESAMPLE_H

#include <stddef.h>
#include <stdint.h>

struct resample {
	int in_rate;
	int out_rate;
	int voices;
	uint32_t step;
	uint32_t pos;
	int16_t last[8];
};

void resample_init(struct resample *r, int in_rate, int out_rate, int voices);
size_t resample_max_out(const struct resample *r, size_t frames);
size_t resample_run(struct resample *r, const int16_t *in, size_t frames, int16_t *out);

#endif
