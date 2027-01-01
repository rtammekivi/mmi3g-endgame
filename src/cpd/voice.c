#include "voice.h"

#include <string.h>

#define LOUD 4

static int16_t be16(const uint8_t *p)
{
	return (int16_t)(p[0] << 8 | p[1]);
}

static int16_t clip(int v)
{
	return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

int pcm_in_open(struct pcm_in *p, int rate, int channels, int out_rate, int out_channels)
{
	memset(p, 0, sizeof(*p));
	if (rate < 8000 || rate > 48000 || channels < 1 || channels > 2)
		return -1;
	p->rate = rate;
	p->channels = channels;
	p->out_rate = out_rate;
	p->out_channels = out_channels;
	p->factor = rate > out_rate && rate % out_rate == 0 ? rate / out_rate : 1;
	resample_init(&p->rs, rate, out_rate, out_channels);
	return 0;
}

size_t pcm_in_max(const struct pcm_in *p, size_t bytes)
{
	return resample_max_out(&p->rs, bytes / (2 * p->channels)) + 1;
}

size_t pcm_in_run(struct pcm_in *p, const uint8_t *be, size_t bytes, int16_t *out)
{
	int16_t in[256 * 2];
	size_t frames = bytes / (2 * p->channels), done = 0;

	if (p->factor > 1) {
		for (; frames; frames--, be += 2 * p->channels) {
			int l = be16(be), r = p->channels > 1 ? be16(be + 2) : l, c;

			p->sum[0] += p->out_channels == 1 ? (l + r) / 2 : l;
			p->sum[1] += r;
			if (++p->count < p->factor)
				continue;
			for (c = 0; c < p->out_channels; c++)
				out[done * p->out_channels + c] = (int16_t)(p->sum[c] / p->factor);
			done++;
			p->count = p->sum[0] = p->sum[1] = 0;
		}
		return done;
	}
	while (frames) {
		size_t n = frames > 256 ? 256 : frames, f;

		for (f = 0; f < n; f++, be += 2 * p->channels) {
			int l = be16(be), r = p->channels > 1 ? be16(be + 2) : l;

			if (p->out_channels == 1) {
				in[f] = (int16_t)((l + r) / 2);
			} else {
				in[2 * f] = (int16_t)l;
				in[2 * f + 1] = (int16_t)r;
			}
		}
		done += resample_run(&p->rs, in, n, out + done * p->out_channels);
		frames -= n;
	}
	return done;
}

int pcm_loud(const uint8_t *be, size_t bytes)
{
	size_t i;

	for (i = 0; i + 1 < bytes; i += 2) {
		int v = be16(be + i);

		if (v > LOUD || v < -LOUD)
			return 1;
	}
	return 0;
}

void pcm_to_be(const int16_t *in, size_t n, uint8_t *out)
{
	size_t i;

	for (i = 0; i < n; i++) {
		out[2 * i] = (uint8_t)((uint16_t)in[i] >> 8);
		out[2 * i + 1] = (uint8_t)in[i];
	}
}

void voice_mix_put(struct voice_mix *m, const int16_t *p, size_t n)
{
	size_t i;

	for (i = 0; i < n && m->len < VOICE_MIX; i++)
		m->buf[(m->rd + m->len++) % VOICE_MIX] = p[i];
}

void voice_mix_add(struct voice_mix *m, int16_t *p, size_t n)
{
	size_t i;

	for (i = 0; i < n && m->len; i++) {
		p[i] = clip(p[i] + m->buf[m->rd]);
		m->rd = (m->rd + 1) % VOICE_MIX;
		m->len--;
	}
}
