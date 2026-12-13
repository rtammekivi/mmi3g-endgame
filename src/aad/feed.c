#include <stdlib.h>
#include <string.h>

#include "feed.h"

static const uint8_t sc4[4] = { 0, 0, 0, 1 };
static const uint8_t fill_hdr[5] = { 0, 0, 0, 1, 0x0c };
static const uint8_t fill_end[1] = { 0x80 };
static const uint8_t ts_uuid[16] = { 'A', 'A', 'D', 't', 's', 'M', 'M', 'I', '3', 'G', 'h', '2', '6', '4', '!', '!' };

static size_t find_sc(const uint8_t *p, size_t n, size_t i)
{
	for (; i + 2 < n; i++)
		if (!p[i] && !p[i + 1] && p[i + 2] == 1)
			return i;
	return n;
}

static int nal_next(const uint8_t *p, size_t n, size_t *pos, size_t *s, size_t *e)
{
	size_t i = *pos, j;

	while (i < n) {
		*s = i + 3;
		j = find_sc(p, n, *s);
		for (*e = j; *e > *s && !p[*e - 1]; (*e)--)
			;
		*pos = j;
		if (*e > *s)
			return 1;
		i = j;
	}
	return 0;
}

static void keep(uint8_t **buf, size_t *len, const uint8_t *p, size_t n)
{
	uint8_t *b = realloc(*buf, n + 4);

	if (!b)
		return;
	memcpy(b, sc4, 4);
	memcpy(b + 4, p, n);
	*buf = b;
	*len = n + 4;
}

static uint64_t tail(const struct feed *f)
{
	return f->head > f->size ? f->head - f->size : 0;
}

static long au_find(const struct feed *f, uint64_t g)
{
	unsigned lo = f->naus > FEED_AUS ? f->naus - FEED_AUS : 0, hi = f->naus;

	if (lo == hi || f->au[lo % FEED_AUS].off > g)
		return -1;
	while (hi - lo > 1) {
		unsigned m = lo + (hi - lo) / 2;

		if (f->au[m % FEED_AUS].off <= g)
			lo = m;
		else
			hi = m;
	}
	return lo;
}

static uint64_t lag(const struct feed *f, uint64_t g, uint64_t ms)
{
	long k = au_find(f, g);

	if (k < 0)
		return ~(uint64_t)0;
	return ms > f->au[k % FEED_AUS].ms ? ms - f->au[k % FEED_AUS].ms : 0;
}

static uint64_t au_next(const struct feed *f, uint64_t g)
{
	long k = au_find(f, g);

	if (k < 0)
		return f->naus > FEED_AUS ? f->au[(f->naus - FEED_AUS) % FEED_AUS].off : f->head;
	if ((unsigned)k + 1 < f->naus)
		return f->au[(k + 1) % FEED_AUS].off;
	return f->head;
}

static int au_start(const struct feed *f, uint64_t g)
{
	long k = au_find(f, g);

	return k >= 0 && f->au[k % FEED_AUS].off == g;
}

size_t feed_ts_sei(uint8_t *out, uint64_t us)
{
	uint32_t lo = (uint32_t)us, hi = (uint32_t)(us >> 32), v;
	int i, b;

	memcpy(out, sc4, 4);
	out[4] = 0x06;
	out[5] = 5;
	out[6] = 24;
	memcpy(out + 7, ts_uuid, 16);
	for (i = 0; i < 8; i++) {
		b = 7 * (7 - i);
		if (b >= 32)
			v = hi >> (b - 32);
		else if (b)
			v = lo >> b | hi << (32 - b);
		else
			v = lo;
		out[23 + i] = 0x80 | (uint8_t)(v & 0x7f);
	}
	out[31] = 0x80;
	return FEED_SEI_LEN;
}

int feed_has_picture(const uint8_t *p, size_t n)
{
	size_t pos = find_sc(p, n, 0), s, e;
	int t;

	while (nal_next(p, n, &pos, &s, &e)) {
		t = p[s] & 0x1f;
		if (t == 1 || t == 5)
			return 1;
	}
	return 0;
}

int feed_init(struct feed *f, size_t size)
{
	memset(f, 0, sizeof(*f));
	f->ring = malloc(size);
	if (!f->ring)
		return -1;
	f->size = size;
	f->pad_ms = 40;
	f->lag_ms = 1000;
	f->far = 16 << 20;
	return 0;
}

void feed_reset(struct feed *f)
{
	free(f->sps);
	free(f->pps);
	free(f->idr);
	f->sps = f->pps = f->idr = NULL;
	f->sps_len = f->pps_len = f->idr_len = 0;
	f->idr_start = f->idr_end = f->head;
	f->want_idr = 0;
	f->epoch++;
	f->active = 1;
}

void feed_stop(struct feed *f)
{
	f->active = 0;
}

int feed_ready(const struct feed *f)
{
	return f->active && f->sps_len && f->pps_len && f->idr_len;
}

int feed_take_want_idr(struct feed *f)
{
	int v = f->want_idr;

	f->want_idr = 0;
	return v;
}

void feed_put(struct feed *f, const uint8_t *p, size_t n, uint64_t ms)
{
	size_t pos, s, e, rest = 0, k = 0, done = 0;
	uint8_t *b;
	int idr = 0, t;

	if (!n || n > f->size / 2)
		return;
	pos = find_sc(p, n, 0);
	while (nal_next(p, n, &pos, &s, &e)) {
		t = p[s] & 0x1f;
		if (t == 7)
			keep(&f->sps, &f->sps_len, p + s, e - s);
		else if (t == 8)
			keep(&f->pps, &f->pps_len, p + s, e - s);
		else
			rest += e - s + 4;
		if (t == 5)
			idr = 1;
	}
	if (idr && (b = malloc(rest))) {
		pos = find_sc(p, n, 0);
		while (nal_next(p, n, &pos, &s, &e)) {
			t = p[s] & 0x1f;
			if (t == 7 || t == 8)
				continue;
			memcpy(b + k, sc4, 4);
			memcpy(b + k + 4, p + s, e - s);
			k += e - s + 4;
		}
		free(f->idr);
		f->idr = b;
		f->idr_len = k;
		f->idr_start = f->head;
		f->idr_end = f->head + n;
		f->idr_seq++;
	}
	while (done < n) {
		size_t o = (f->head + done) % f->size, c = f->size - o;

		if (c > n - done)
			c = n - done;
		memcpy(f->ring + o, p + done, c);
		done += c;
	}
	f->au[f->naus % FEED_AUS].off = f->head;
	f->au[f->naus % FEED_AUS].ms = ms;
	f->naus++;
	f->head += n;
}

void feed_reader_init(struct feed_reader *r)
{
	memset(r, 0, sizeof(*r));
}

void feed_reader_free(struct feed_reader *r)
{
	free(r->pre);
	free(r->old);
	r->pre = r->old = NULL;
}

void feed_reader_seek(struct feed_reader *r, uint64_t off)
{
	if (!off)
		r->synced = 0;
	r->waiting = 0;
}

static int resync(struct feed *f, struct feed_reader *r, uint64_t pos, uint64_t ms)
{
	size_t n = f->sps_len + f->pps_len + f->idr_len;
	uint8_t *b = malloc(n);

	if (!b)
		return -1;
	memcpy(b, f->sps, f->sps_len);
	memcpy(b + f->sps_len, f->pps, f->pps_len);
	memcpy(b + f->sps_len + f->pps_len, f->idr, f->idr_len);
	free(r->old);
	r->old = r->pre;
	r->pre = b;
	r->pre_len = n;
	r->pre_start = pos;
	r->live = f->idr_end;
	r->base = pos + n;
	r->synced = 1;
	r->epoch = f->epoch;
	r->want = 0;
	r->hold = 0;
	r->resyncs++;
	if (f->idr_end < tail(f) || (f->idr_end < f->head && lag(f, f->idr_end, ms) > f->lag_ms)) {
		r->live = f->head;
		r->hold = 1;
		r->hold_ms = ms;
		r->want = 1;
		f->want_idr = 1;
		r->jumps++;
	}
	return 0;
}

static uint8_t *grow(uint8_t **buf, size_t *len, size_t n, int c)
{
	uint8_t *b;

	if (*len >= n)
		return *buf;
	b = realloc(*buf, n);
	if (!b)
		return NULL;
	memset(b, c, n);
	*buf = b;
	*len = n;
	return b;
}

static int pad(struct feed *f, size_t n, struct feed_iov *iov, int *k)
{
	if (n < sizeof(fill_hdr) + 1) {
		if (!grow(&f->zero, &f->zero_len, n, 0))
			return -1;
		iov[*k].p = f->zero;
		iov[(*k)++].n = n;
		return 0;
	}
	if (n > sizeof(fill_hdr) + 1 && !grow(&f->fill, &f->fill_len, n - sizeof(fill_hdr) - 1, 0xff))
		return -1;
	iov[*k].p = fill_hdr;
	iov[(*k)++].n = sizeof(fill_hdr);
	if (n > sizeof(fill_hdr) + 1) {
		iov[*k].p = f->fill;
		iov[(*k)++].n = n - sizeof(fill_hdr) - 1;
	}
	iov[*k].p = fill_end;
	iov[(*k)++].n = 1;
	return 0;
}

long feed_read(struct feed *f, struct feed_reader *r, uint64_t off, size_t want, uint64_t ms, struct feed_iov *iov,
	       int *niov)
{
	size_t total = 0, n;
	uint64_t pos = off, g, end;
	int k = 0;

	*niov = 0;
	free(r->old);
	r->old = NULL;
	if (!want)
		return 0;
	if (r->synced && r->epoch != f->epoch)
		return 0;
	if (!r->synced || off < r->pre_start) {
		if (!feed_ready(f))
			return f->active ? FEED_WAIT : 0;
		if (resync(f, r, off, ms) < 0)
			return FEED_WAIT;
	}
	while (total < want && k < FEED_IOV - 3) {
		if (pos < r->pre_start + r->pre_len) {
			n = r->pre_start + r->pre_len - pos;
			if (n > want - total)
				n = want - total;
			iov[k].p = r->pre + (pos - r->pre_start);
			iov[k++].n = n;
			total += n;
			pos += n;
			continue;
		}
		if (r->hold) {
			if (f->idr_start >= r->live) {
				if (resync(f, r, pos, ms) < 0)
					return FEED_WAIT;
				r->switches++;
				continue;
			}
			if (ms - r->hold_ms < FEED_HOLD_MS) {
				f->want_idr = 1;
				break;
			}
			r->hold = 0;
			r->live = f->head;
			r->base = pos;
		}
		g = r->live + (pos - r->base);
		if (g < tail(f)) {
			if (total)
				break;
			r->overruns++;
			if (resync(f, r, pos, ms) < 0)
				return FEED_WAIT;
			continue;
		}
		if (g > f->head + f->far) {
			if (total)
				break;
			r->fars++;
			if (!grow(&f->zero, &f->zero_len, want, 0))
				return 0;
			iov[0].p = f->zero;
			iov[0].n = want;
			*niov = 1;
			return want;
		}
		if (g >= f->head)
			break;
		if (f->idr_start > g && (r->want || lag(f, g, ms) > f->lag_ms)) {
			if (au_start(f, g)) {
				if (resync(f, r, pos, ms) < 0)
					return FEED_WAIT;
				r->switches++;
				continue;
			}
			end = au_next(f, g);
		} else {
			if (!r->want && lag(f, g, ms) > f->lag_ms) {
				r->want = 1;
				f->want_idr = 1;
			}
			end = f->head;
		}
		n = end - g;
		if (n > f->size - g % f->size)
			n = f->size - g % f->size;
		if (n > want - total)
			n = want - total;
		iov[k].p = f->ring + g % f->size;
		iov[k++].n = n;
		total += n;
		pos += n;
	}
	if (total < want && f->active) {
		if (!r->waiting) {
			r->waiting = 1;
			r->wait_ms = ms;
		}
		if (!total || !f->pad_ms || ms - r->wait_ms < f->pad_ms || pad(f, want - total, iov, &k) < 0)
			return FEED_WAIT;
		r->pads++;
		r->base += want - total;
		total = want;
	}
	r->waiting = 0;
	*niov = k;
	return total;
}
