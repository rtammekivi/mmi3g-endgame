#include <string.h>

#include "adb.h"

#define NW RSA_WORDS
#define PW (NW / 2)
#define E 65537
#define SIEVE 2000
#define ROUNDS 8

struct source {
	void (*random)(void *ctx, uint8_t *p, size_t n);
	void *ctx;
	unsigned *tried, *tested;
};

struct mont {
	uint32_t n0inv;
	uint32_t one[PW], rr[PW];
};

static uint16_t small[SIEVE / 4];
static int nsmall;

static void sieve(void)
{
	int i, k;

	nsmall = 0;
	for (i = 3; i < SIEVE; i += 2) {
		for (k = 0; k < nsmall && i % small[k]; k++)
			;
		if (k == nsmall)
			small[nsmall++] = i;
	}
}

static uint32_t rest(const uint32_t *a, int k, uint32_t m)
{
	uint32_t r = 0;
	int i, s;

	for (i = k - 1; i >= 0; i--)
		for (s = 24; s >= 0; s -= 8)
			r = (r << 8 | (a[i] >> s & 0xff)) % m;
	return r;
}

static void twice(uint32_t *x, const uint32_t *n, int k)
{
	uint32_t carry = 0;
	int i;

	for (i = 0; i < k; i++) {
		uint32_t v = x[i];

		x[i] = v << 1 | carry;
		carry = v >> 31;
	}
	if (carry || bn_geq(x, n, k))
		bn_sub(x, n, k);
}

static void square_of_r(uint32_t *x, const uint32_t *n, int k)
{
	int i;

	memset(x, 0, k * sizeof(x[0]));
	bn_sub(x, n, k);
	for (i = 0; i < 32 * k; i++)
		twice(x, n, k);
}

static void draw(const struct source *src, uint32_t *x, int k)
{
	uint8_t b[4 * PW];
	int i;

	src->random(src->ctx, b, 4 * k);
	for (i = 0; i < k; i++)
		x[i] = b[4 * i] | b[4 * i + 1] << 8 | b[4 * i + 2] << 16 | (uint32_t)b[4 * i + 3] << 24;
	memset(b, 0, sizeof(b));
}

static int passes(const struct mont *m, const uint32_t *p, const uint32_t *a)
{
	uint32_t x[PW], am[PW], minus[PW];
	int i, twos = 1, started = 0;

	while (!(p[twos / 32] >> (twos % 32) & 1))
		twos++;
	memcpy(minus, p, sizeof(minus));
	bn_sub(minus, m->one, PW);
	bn_montmul(am, a, m->rr, p, m->n0inv, PW);
	memcpy(x, m->one, sizeof(x));
	for (i = 32 * PW - 1; i >= twos; i--) {
		if (started)
			bn_montmul(x, x, x, p, m->n0inv, PW);
		if (p[i / 32] >> (i % 32) & 1) {
			bn_montmul(x, x, am, p, m->n0inv, PW);
			started = 1;
		}
	}
	if (!memcmp(x, m->one, sizeof(x)) || !memcmp(x, minus, sizeof(x)))
		return 1;
	for (i = 1; i < twos; i++) {
		bn_montmul(x, x, x, p, m->n0inv, PW);
		if (!memcmp(x, minus, sizeof(x)))
			return 1;
		if (!memcmp(x, m->one, sizeof(x)))
			return 0;
	}
	return 0;
}

static void prime(const struct source *src, uint32_t *p)
{
	struct mont m;
	uint32_t a[PW];
	int i;

	for (;;) {
		draw(src, p, PW);
		p[PW - 1] |= 0xc0000000;
		p[0] |= 1;
		++*src->tried;
		if (rest(p, PW, E) == 1)
			continue;
		for (i = 0; i < nsmall && rest(p, PW, small[i]); i++)
			;
		if (i < nsmall)
			continue;
		m.n0inv = bn_n0inv(p[0]);
		memset(m.one, 0, sizeof(m.one));
		bn_sub(m.one, p, PW);
		square_of_r(m.rr, p, PW);
		for (i = 0; i < ROUNDS; i++) {
			draw(src, a, PW);
			a[PW - 1] &= 0x7fffffff;
			++*src->tested;
			if (!passes(&m, p, a))
				break;
		}
		if (i == ROUNDS)
			return;
	}
}

static void multiply(uint32_t *r, const uint32_t *a, const uint32_t *b)
{
	int i, j;

	memset(r, 0, NW * sizeof(r[0]));
	for (i = 0; i < PW; i++) {
		uint32_t carry = 0;

		for (j = 0; j < PW; j++) {
			uint64_t s = (uint64_t)a[i] * b[j] + r[i + j] + carry;

			r[i + j] = (uint32_t)s;
			carry = (uint32_t)(s >> 32);
		}
		r[i + PW] = carry;
	}
}

static uint32_t inverse(uint32_t a, uint32_t m)
{
	int32_t t = 0, nt = 1, r = m, nr = a;

	while (nr) {
		int32_t q = r / nr, x = t - q * nt;

		t = nt;
		nt = x;
		x = r - q * nr;
		r = nr;
		nr = x;
	}
	return t < 0 ? t + (int32_t)m : t;
}

static void store(uint8_t *le, const uint32_t *x)
{
	int i;

	for (i = 0; i < NW; i++) {
		le[4 * i] = x[i];
		le[4 * i + 1] = x[i] >> 8;
		le[4 * i + 2] = x[i] >> 16;
		le[4 * i + 3] = x[i] >> 24;
	}
}

int rsa_generate(uint8_t *key, void (*random)(void *ctx, uint8_t *p, size_t n), void *ctx, unsigned *tried,
		 unsigned *tested)
{
	struct source src = { random, ctx, tried, tested };
	uint32_t p[PW], q[PW], n[NW], phi[NW], d[NW + 1], rr[NW];
	uint32_t k, carry, left = 0;
	int i, s, ok;

	*tried = *tested = 0;
	sieve();
	prime(&src, p);
	do
		prime(&src, q);
	while (!memcmp(p, q, sizeof(p)));
	multiply(n, p, q);
	p[0] &= ~1u;
	q[0] &= ~1u;
	multiply(phi, p, q);
	k = E - inverse(rest(phi, NW, E), E);
	carry = 1;
	for (i = 0; i < NW; i++) {
		uint64_t v = (uint64_t)phi[i] * k + carry;

		d[i] = (uint32_t)v;
		carry = (uint32_t)(v >> 32);
	}
	d[NW] = carry;
	for (i = NW; i >= 0; i--) {
		uint32_t w = 0;

		for (s = 24; s >= 0; s -= 8) {
			left = left << 8 | (d[i] >> s & 0xff);
			w = w << 8 | left / E;
			left %= E;
		}
		d[i] = w;
	}
	square_of_r(rr, n, NW);
	ok = !left && !d[NW] && n[NW - 1] >> 31;
	if (ok) {
		store(key, n);
		store(key + 4 * NW, d);
		store(key + 8 * NW, rr);
	}
	memset(p, 0, sizeof(p));
	memset(q, 0, sizeof(q));
	memset(phi, 0, sizeof(phi));
	memset(d, 0, sizeof(d));
	return ok ? 0 : -1;
}
