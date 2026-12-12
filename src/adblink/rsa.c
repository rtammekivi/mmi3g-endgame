#include <string.h>

#include "adb.h"

#define W 64

static const uint8_t sha1_info[15] = {
	0x30, 0x21, 0x30, 0x09, 0x06, 0x05, 0x2b, 0x0e, 0x03, 0x02, 0x1a, 0x05, 0x00, 0x04, 0x14,
};

static void load(uint32_t *x, const uint8_t *le)
{
	int i;

	for (i = 0; i < W; i++)
		x[i] = le[4 * i] | le[4 * i + 1] << 8 | le[4 * i + 2] << 16 | (uint32_t)le[4 * i + 3] << 24;
}

static int geq(const uint32_t *a, const uint32_t *b)
{
	int i;

	for (i = W - 1; i >= 0; i--)
		if (a[i] != b[i])
			return a[i] > b[i];
	return 1;
}

static void sub(uint32_t *a, const uint32_t *b)
{
	uint32_t borrow = 0;
	int i;

	for (i = 0; i < W; i++) {
		uint64_t d = (uint64_t)a[i] - b[i] - borrow;

		a[i] = (uint32_t)d;
		borrow = (uint32_t)(d >> 32) & 1;
	}
}

static void montmul(uint32_t *r, const uint32_t *a, const uint32_t *b, const uint32_t *n, uint32_t n0inv)
{
	uint32_t t[W + 2];
	int i, j;

	memset(t, 0, sizeof(t));
	for (i = 0; i < W; i++) {
		uint32_t carry = 0, m;
		uint64_t s;

		for (j = 0; j < W; j++) {
			s = (uint64_t)a[j] * b[i] + t[j] + carry;
			t[j] = (uint32_t)s;
			carry = (uint32_t)(s >> 32);
		}
		s = (uint64_t)t[W] + carry;
		t[W] = (uint32_t)s;
		t[W + 1] = (uint32_t)(s >> 32);
		m = t[0] * n0inv;
		s = (uint64_t)m * n[0] + t[0];
		carry = (uint32_t)(s >> 32);
		for (j = 1; j < W; j++) {
			s = (uint64_t)m * n[j] + t[j] + carry;
			t[j - 1] = (uint32_t)s;
			carry = (uint32_t)(s >> 32);
		}
		s = (uint64_t)t[W] + carry;
		t[W - 1] = (uint32_t)s;
		t[W] = t[W + 1] + (uint32_t)(s >> 32);
	}
	if (t[W] || geq(t, n))
		sub(t, n);
	memcpy(r, t, W * sizeof(uint32_t));
}

int rsa_sign_sha1(const uint8_t *key, const uint8_t *token, size_t n, uint8_t *sig)
{
	uint32_t mod[W], d[W], rr[W], m[W], acc[W], one[W];
	uint8_t em[4 * W];
	uint32_t n0inv, inv;
	int i, bit, started = 0;

	if (n != 20)
		return -1;
	load(mod, key);
	load(d, key + 4 * W);
	load(rr, key + 8 * W);
	inv = mod[0];
	for (i = 0; i < 5; i++)
		inv *= 2 - mod[0] * inv;
	n0inv = -inv;

	memset(em, 0xff, sizeof(em));
	em[0] = 0;
	em[1] = 1;
	em[sizeof(em) - 36] = 0;
	memcpy(em + sizeof(em) - 35, sha1_info, sizeof(sha1_info));
	memcpy(em + sizeof(em) - 20, token, 20);
	for (i = 0; i < W; i++) {
		const uint8_t *p = em + sizeof(em) - 4 * (i + 1);

		m[i] = (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
	}

	memset(one, 0, sizeof(one));
	one[0] = 1;
	montmul(m, m, rr, mod, n0inv);
	montmul(acc, one, rr, mod, n0inv);
	for (i = W * 32 - 1; i >= 0; i--) {
		bit = d[i / 32] >> (i % 32) & 1;
		if (started)
			montmul(acc, acc, acc, mod, n0inv);
		if (bit) {
			montmul(acc, acc, m, mod, n0inv);
			started = 1;
		}
	}
	montmul(acc, acc, one, mod, n0inv);
	for (i = 0; i < W; i++) {
		uint8_t *p = sig + 4 * W - 4 * (i + 1);

		p[0] = acc[i] >> 24;
		p[1] = acc[i] >> 16;
		p[2] = acc[i] >> 8;
		p[3] = acc[i];
	}
	return 4 * W;
}
