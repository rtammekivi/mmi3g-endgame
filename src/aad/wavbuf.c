#include <string.h>

#include "wavbuf.h"

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

void wav_header(struct wav_ring *r, int rate, int voices, uint32_t size)
{
	uint8_t *h = r->hdr;

	memcpy(h, "RIFF", 4);
	put32(h + 4, size - 8);
	memcpy(h + 8, "WAVEfmt ", 8);
	put32(h + 16, 16);
	h[20] = 1;
	h[21] = 0;
	h[22] = voices;
	h[23] = 0;
	put32(h + 24, rate);
	put32(h + 28, rate * voices * 2);
	h[32] = voices * 2;
	h[33] = 0;
	h[34] = 16;
	h[35] = 0;
	memcpy(h + 36, "data", 4);
	put32(h + 40, size - WAV_HDR);
	r->size = size;
}

void wav_ring_put(struct wav_ring *r, const uint8_t *p, size_t n)
{
	size_t off, first;

	while (n) {
		off = (size_t)(r->wr % r->cap);
		first = r->cap - off < n ? r->cap - off : n;
		memcpy(r->buf + off, p, first);
		r->wr += first;
		p += first;
		n -= first;
	}
}

int64_t wav_ring_base(const struct wav_ring *r, size_t back)
{
	uint64_t b;

	if (back > r->cap / 2)
		back = r->cap / 2;
	b = r->wr > back ? r->wr - back : 0;
	return (int64_t)(b - b % 4);
}

static int add(struct wav_seg *seg, int k, int max, const uint8_t *p, size_t n)
{
	if (!n || k >= max)
		return k;
	seg[k].p = p;
	seg[k].n = n;
	return k + 1;
}

int wav_map(const struct wav_ring *r, int64_t *base, uint64_t off, size_t want, int may_pad, int64_t floor,
            struct wav_seg *seg, int max, size_t *len, unsigned *flags)
{
	int64_t p, wr = (int64_t)r->wr, cap = (int64_t)r->cap, jump;
	size_t n = 0, rest, avail, take, at, first;
	int k = 0;

	*len = 0;
	if (off >= r->size)
		return 0;
	if (want > r->size - off)
		want = (size_t)(r->size - off);
	if (off < WAV_HDR) {
		n = WAV_HDR - (size_t)off < want ? WAV_HDR - (size_t)off : want;
		k = add(seg, k, max, r->hdr + off, n);
		off += n;
	}
	rest = want - n;
	if (!rest) {
		*len = n;
		return k;
	}
	p = *base + (int64_t)(off - WAV_HDR);
	if (p < floor) {
		size_t gap = floor > p + (int64_t)rest ? rest : (size_t)(floor - p);

		k = add(seg, k, max, NULL, gap);
		p += (int64_t)gap;
		rest -= gap;
		if (!rest) {
			*len = want;
			return k;
		}
	}
	if (p < 0 || p < wr - cap) {
		jump = wr > cap / 2 ? wr - cap / 2 : 0;
		jump -= jump % 4;
		*base += jump - p;
		p = jump;
		*flags |= WAV_JUMP;
	}
	if (p > wr + cap) {
		*flags |= WAV_FAR;
		k = add(seg, k, max, NULL, rest);
		*len = want;
		return k;
	}
	avail = p < wr ? (size_t)(wr - p) : 0;
	if (avail < rest && !may_pad)
		return WAV_WAIT;
	take = rest < avail ? rest : avail;
	at = (size_t)((uint64_t)p % r->cap);
	first = r->cap - at < take ? r->cap - at : take;
	k = add(seg, k, max, r->buf + at, first);
	k = add(seg, k, max, r->buf, take - first);
	if (take < rest) {
		k = add(seg, k, max, NULL, rest - take);
		*base -= (int64_t)(rest - take);
		*flags |= WAV_PAD;
	}
	*len = want;
	return k;
}
