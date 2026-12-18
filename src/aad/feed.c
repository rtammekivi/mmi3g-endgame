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

size_t feed_pad_sei(uint8_t *out, size_t total)
{
	static const uint8_t pad_uuid[16] = { 'A', 'A', 'D', 'p', 'a', 'd', 'M', 'M', 'I', '3', 'G', 'h', '2', '6', '4', '!' };
	size_t body, k = 0, i;

	if (total < 64)
		return 0;
	body = total - 8 - (total - 8) / 255 - 1;
	memcpy(out, sc4, 4);
	k = 4;
	out[k++] = 0x06;
	out[k++] = 5;
	for (i = body; i >= 255; i -= 255)
		out[k++] = 0xff;
	out[k++] = (uint8_t)i;
	memcpy(out + k, pad_uuid, 16);
	k += 16;
	memset(out + k, 0xff, body - 16);
	k += body - 16;
	out[k++] = 0x80;
	return k;
}

int feed_has_idr(const uint8_t *p, size_t n)
{
	size_t pos = find_sc(p, n, 0), s, e;

	while (nal_next(p, n, &pos, &s, &e))
		if ((p[s] & 0x1f) == 5)
			return 1;
	return 0;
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

struct bits {
	const uint8_t *p;
	size_t n, pos;
};

struct bitw {
	uint8_t *p;
	size_t cap, pos;
};

static int get1(struct bits *b)
{
	int v;

	if (b->pos >= b->n * 8)
		return -1;
	v = b->p[b->pos >> 3] >> (7 - (b->pos & 7)) & 1;
	b->pos++;
	return v;
}

static int getn(struct bits *b, int k, uint32_t *v)
{
	int x;

	*v = 0;
	while (k--) {
		if ((x = get1(b)) < 0)
			return -1;
		*v = *v << 1 | x;
	}
	return 0;
}

static int getue(struct bits *b, uint32_t *v)
{
	int z = 0, x;
	uint32_t r;

	while ((x = get1(b)) == 0)
		if (++z > 31)
			return -1;
	if (x < 0 || getn(b, z, &r) < 0)
		return -1;
	*v = (1u << z) - 1 + r;
	return 0;
}

static int put1(struct bitw *w, int v)
{
	if (w->pos >= w->cap * 8)
		return -1;
	if (!(w->pos & 7))
		w->p[w->pos >> 3] = 0;
	if (v)
		w->p[w->pos >> 3] |= 0x80 >> (w->pos & 7);
	w->pos++;
	return 0;
}

static int putue(struct bitw *w, uint32_t v)
{
	int z = 0, i;
	uint32_t x = v + 1;

	while (x >> (z + 1))
		z++;
	for (i = 0; i < z; i++)
		if (put1(w, 0) < 0)
			return -1;
	for (i = z; i >= 0; i--)
		if (put1(w, x >> i & 1) < 0)
			return -1;
	return 0;
}

static int copybits(struct bits *b, struct bitw *w, size_t end)
{
	while (b->pos < end)
		if (put1(w, get1(b)) < 0)
			return -1;
	return 0;
}

static size_t unescape(const uint8_t *p, size_t n, uint8_t *out)
{
	size_t i, k = 0, z = 0;

	for (i = 0; i < n; i++) {
		if (z >= 2 && p[i] == 3) {
			z = 0;
			continue;
		}
		z = p[i] ? 0 : z + 1;
		out[k++] = p[i];
	}
	return k;
}

static size_t escape(const uint8_t *p, size_t n, uint8_t *out)
{
	size_t i, k = 0, z = 0;

	for (i = 0; i < n; i++) {
		if (z >= 2 && p[i] <= 3) {
			out[k++] = 3;
			z = 0;
		}
		z = p[i] ? 0 : z + 1;
		out[k++] = p[i];
	}
	return k;
}

static size_t sps_crop(const uint8_t *nal, size_t n, unsigned width, int left, uint8_t *out)
{
	uint8_t rb[256], wb[256];
	struct bits b;
	struct bitw w;
	uint32_t v, prof, w_mbs, frame_only, i, k;
	size_t len, last;

	if (n < 4 || n > sizeof(rb))
		return 0;
	len = unescape(nal + 1, n - 1, rb);
	while (len && !rb[len - 1])
		len--;
	if (!len)
		return 0;
	b.p = rb;
	b.n = len;
	b.pos = 24;
	prof = rb[0];
	if (getue(&b, &v) < 0)
		return 0;
	if (prof == 100 || prof == 110 || prof == 122 || prof == 244 || prof == 44 || prof == 83 || prof == 86 ||
	    prof == 118 || prof == 128 || prof == 138 || prof == 139 || prof == 134 || prof == 135) {
		if (getue(&b, &v) < 0 || v != 1)
			return 0;
		if (getue(&b, &v) < 0 || getue(&b, &v) < 0 || get1(&b) < 0 || get1(&b) != 0)
			return 0;
	}
	if (getue(&b, &v) < 0 || getue(&b, &k) < 0)
		return 0;
	if (k == 0) {
		if (getue(&b, &v) < 0)
			return 0;
	} else if (k == 1) {
		if (get1(&b) < 0 || getue(&b, &v) < 0 || getue(&b, &v) < 0 || getue(&b, &k) < 0)
			return 0;
		for (i = 0; i < k; i++)
			if (getue(&b, &v) < 0)
				return 0;
	}
	if (getue(&b, &v) < 0 || get1(&b) < 0 || getue(&b, &w_mbs) < 0 || getue(&b, &v) < 0)
		return 0;
	if ((frame_only = get1(&b)) != 1)
		return 0;
	if (get1(&b) < 0)
		return 0;
	if ((w_mbs + 1) * 16 <= width)
		return 0;
	if (get1(&b) != 0)
		return 0;
	last = len * 8 - 1;
	while (!(rb[last >> 3] >> (7 - (last & 7)) & 1))
		last--;
	w.p = wb;
	w.cap = sizeof(wb);
	w.pos = 0;
	k = b.pos - 1;
	b.pos = 0;
	if (copybits(&b, &w, k) < 0 || put1(&w, 1) < 0)
		return 0;
	v = (w_mbs + 1) * 16 - width;
	if (left < 0 || (unsigned)left > v)
		left = v / 2;
	if (putue(&w, left / 2) < 0 || putue(&w, (v - left) / 2) < 0 || putue(&w, 0) < 0 || putue(&w, 0) < 0)
		return 0;
	b.pos = k + 1;
	if (copybits(&b, &w, last) < 0 || put1(&w, 1) < 0)
		return 0;
	while (w.pos & 7)
		if (put1(&w, 0) < 0)
			return 0;
	out[0] = nal[0];
	return 1 + escape(wb, w.pos / 8, out + 1);
}

size_t feed_crop(const uint8_t *p, size_t n, unsigned width, int left, uint8_t *out)
{
	size_t pos = find_sc(p, n, 0), s, e, k = 0, m;
	int changed = 0;

	if (pos == n)
		return 0;
	while (nal_next(p, n, &pos, &s, &e)) {
		memcpy(out + k, sc4, 4);
		k += 4;
		if ((p[s] & 0x1f) == 7 && (m = sps_crop(p + s, e - s, width, left, out + k)) > 0) {
			k += m;
			changed = 1;
			continue;
		}
		memcpy(out + k, p + s, e - s);
		k += e - s;
	}
	return changed ? k : 0;
}

int feed_init(struct feed *f, size_t size)
{
	memset(f, 0, sizeof(*f));
	f->ring = malloc(size);
	if (!f->ring)
		return -1;
	f->size = size;
	f->pad_ms = 1;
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

unsigned feed_reader_lag(const struct feed *f, const struct feed_reader *r, uint64_t pos, uint64_t ms)
{
	uint64_t g, l;

	if (!r->synced || r->epoch != f->epoch || pos < r->base)
		return 0;
	g = r->live + (pos - r->base);
	if (g >= f->head)
		return 0;
	l = lag(f, g, ms);
	return l > 0xffffffffULL ? 0xffffffffU : (unsigned)l;
}

unsigned feed_undecoded(const struct feed *f, const struct feed_reader *r, uint64_t pos, uint64_t ms, size_t behind,
			size_t per_au, unsigned *unread, unsigned *age_ms)
{
	unsigned lo = f->naus > FEED_AUS ? f->naus - FEED_AUS : 0, u, k, n = 0, oldest;
	uint64_t g, end, t;
	size_t sz;
	long i;

	*unread = *age_ms = 0;
	if (!r->synced || r->epoch != f->epoch || lo == f->naus)
		return 0;
	g = pos < r->base ? r->live : r->live + (pos - r->base);
	i = au_find(f, g);
	u = i < 0 ? lo : f->au[i % FEED_AUS].off == g ? (unsigned)i : (unsigned)i + 1;
	*unread = f->naus - u;
	oldest = u;
	for (k = u; behind && k > lo; ) {
		k--;
		end = k + 1 < f->naus ? f->au[(k + 1) % FEED_AUS].off : f->head;
		sz = (size_t)(end - f->au[k % FEED_AUS].off) + per_au;
		n++;
		oldest = k;
		if (behind <= sz)
			break;
		behind -= sz;
	}
	if (oldest < f->naus) {
		t = f->au[oldest % FEED_AUS].ms;
		*age_ms = ms > t ? (unsigned)(ms - t) : 0;
	}
	return n;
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
	r->due_ms = 0;
}

static int resync(struct feed *f, struct feed_reader *r, uint64_t pos, uint64_t ms)
{
	int hold = f->idr_end < tail(f) || (f->idr_end < f->head && lag(f, f->idr_end, ms) > f->lag_ms);
	size_t idr = hold ? 0 : f->idr_len;
	size_t n = f->sps_len + f->pps_len + idr;
	uint8_t *b = malloc(n);

	if (!b)
		return -1;
	memcpy(b, f->sps, f->sps_len);
	memcpy(b + f->sps_len, f->pps, f->pps_len);
	memcpy(b + f->sps_len + f->pps_len, f->idr, idr);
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
	if (hold) {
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
	r->due_ms = 0;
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
		if (!total || !f->pad_ms || ms - r->wait_ms + 1 < f->pad_ms || pad(f, want - total, iov, &k) < 0) {
			if (r->hold)
				r->due_ms = r->hold_ms + FEED_HOLD_MS;
			if (total && f->pad_ms > 1) {
				uint64_t p = r->wait_ms + f->pad_ms - 1;

				if (!r->due_ms || p < r->due_ms)
					r->due_ms = p;
			}
			return FEED_WAIT;
		}
		r->pads++;
		r->base += want - total;
		total = want;
	}
	r->waiting = 0;
	*niov = k;
	return total;
}
