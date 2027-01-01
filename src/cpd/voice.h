#ifndef CPD_VOICE_H
#define CPD_VOICE_H

#include <stddef.h>
#include <stdint.h>

#include "resample.h"

#define VOICE_MIX 16000
#define VOICE_FRAMES 2048

struct pcm_in {
	int rate;
	int channels;
	int out_rate;
	int out_channels;
	int factor;
	int count;
	int sum[2];
	struct resample rs;
};

struct voice_mix {
	int16_t buf[VOICE_MIX];
	size_t rd;
	size_t len;
};

int pcm_in_open(struct pcm_in *p, int rate, int channels, int out_rate, int out_channels);
size_t pcm_in_max(const struct pcm_in *p, size_t bytes);
size_t pcm_in_run(struct pcm_in *p, const uint8_t *be, size_t bytes, int16_t *out);
int pcm_loud(const uint8_t *be, size_t bytes);
void pcm_to_be(const int16_t *in, size_t n, uint8_t *out);
void voice_mix_put(struct voice_mix *m, const int16_t *p, size_t n);
void voice_mix_add(struct voice_mix *m, int16_t *p, size_t n);

#endif
