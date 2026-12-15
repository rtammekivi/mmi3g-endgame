#ifndef AAD_WAVBUF_H
#define AAD_WAVBUF_H

#include <stddef.h>
#include <stdint.h>

#define WAV_HDR 44
#define WAV_WAIT (-1)

#define WAV_JUMP 1
#define WAV_PAD 2
#define WAV_FAR 4

struct wav_ring {
	uint8_t *buf;
	size_t cap;
	uint64_t wr;
	uint64_t size;
	uint8_t hdr[WAV_HDR];
};

struct wav_seg {
	const uint8_t *p;
	size_t n;
};

void wav_header(struct wav_ring *r, int rate, int voices, uint32_t size);
void wav_ring_put(struct wav_ring *r, const uint8_t *p, size_t n);
int64_t wav_ring_base(const struct wav_ring *r, size_t back);
int wav_map(const struct wav_ring *r, int64_t *base, uint64_t off, size_t want, int may_pad, int64_t floor,
            struct wav_seg *seg, int max, size_t *len, unsigned *flags);

#endif
