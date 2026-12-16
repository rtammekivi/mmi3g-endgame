#include <stdio.h>
#include <string.h>

#include "adb.h"

#define W RSA_WORDS
#define E 65537

static const uint8_t sha1_info[15] = {
	0x30, 0x21, 0x30, 0x09, 0x06, 0x05, 0x2b, 0x0e, 0x03, 0x02, 0x1a, 0x05, 0x00, 0x04, 0x14,
};

static void load(uint32_t *x, const uint8_t *le)
{
	int i;

	for (i = 0; i < W; i++)
		x[i] = le[4 * i] | le[4 * i + 1] << 8 | le[4 * i + 2] << 16 | (uint32_t)le[4 * i + 3] << 24;
}

uint32_t bn_n0inv(uint32_t n0)
{
	uint32_t inv = n0;
	int i;

	for (i = 0; i < 5; i++)
		inv *= 2 - n0 * inv;
	return -inv;
}

int bn_geq(const uint32_t *a, const uint32_t *b, int k)
{
	int i;

	for (i = k - 1; i >= 0; i--)
		if (a[i] != b[i])
			return a[i] > b[i];
	return 1;
}

void bn_sub(uint32_t *a, const uint32_t *b, int k)
{
	uint32_t borrow = 0;
	int i;

	for (i = 0; i < k; i++) {
		uint64_t d = (uint64_t)a[i] - b[i] - borrow;

		a[i] = (uint32_t)d;
		borrow = (uint32_t)(d >> 32) & 1;
	}
}

void bn_montmul(uint32_t *r, const uint32_t *a, const uint32_t *b, const uint32_t *n, uint32_t n0inv, int k)
{
	uint32_t t[W + 2];
	int i, j;

	memset(t, 0, sizeof(t));
	for (i = 0; i < k; i++) {
		uint32_t carry = 0, m;
		uint64_t s;

		for (j = 0; j < k; j++) {
			s = (uint64_t)a[j] * b[i] + t[j] + carry;
			t[j] = (uint32_t)s;
			carry = (uint32_t)(s >> 32);
		}
		s = (uint64_t)t[k] + carry;
		t[k] = (uint32_t)s;
		t[k + 1] = (uint32_t)(s >> 32);
		m = t[0] * n0inv;
		s = (uint64_t)m * n[0] + t[0];
		carry = (uint32_t)(s >> 32);
		for (j = 1; j < k; j++) {
			s = (uint64_t)m * n[j] + t[j] + carry;
			t[j - 1] = (uint32_t)s;
			carry = (uint32_t)(s >> 32);
		}
		s = (uint64_t)t[k] + carry;
		t[k - 1] = (uint32_t)s;
		t[k] = t[k + 1] + (uint32_t)(s >> 32);
	}
	if (t[k] || bn_geq(t, n, k))
		bn_sub(t, n, k);
	memcpy(r, t, k * sizeof(uint32_t));
}

static void encode(uint32_t *m, const uint8_t *token)
{
	uint8_t em[4 * W];
	int i;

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
}

int rsa_sign_sha1(const uint8_t *key, const uint8_t *token, size_t n, uint8_t *sig)
{
	uint32_t mod[W], d[W], rr[W], m[W], acc[W], one[W];
	uint32_t n0inv;
	int i, bit, started = 0;

	if (n != 20)
		return -1;
	load(mod, key);
	load(d, key + 4 * W);
	load(rr, key + 8 * W);
	n0inv = bn_n0inv(mod[0]);
	encode(m, token);

	memset(one, 0, sizeof(one));
	one[0] = 1;
	bn_montmul(m, m, rr, mod, n0inv, W);
	bn_montmul(acc, one, rr, mod, n0inv, W);
	for (i = W * 32 - 1; i >= 0; i--) {
		bit = d[i / 32] >> (i % 32) & 1;
		if (started)
			bn_montmul(acc, acc, acc, mod, n0inv, W);
		if (bit) {
			bn_montmul(acc, acc, m, mod, n0inv, W);
			started = 1;
		}
	}
	bn_montmul(acc, acc, one, mod, n0inv, W);
	for (i = 0; i < W; i++) {
		uint8_t *p = sig + 4 * W - 4 * (i + 1);

		p[0] = acc[i] >> 24;
		p[1] = acc[i] >> 16;
		p[2] = acc[i] >> 8;
		p[3] = acc[i];
	}
	return 4 * W;
}

int rsa_verify_sha1(const uint8_t *key, const uint8_t *token, const uint8_t *sig)
{
	uint32_t mod[W], rr[W], m[W], s[W], acc[W], one[W];
	uint32_t n0inv;
	int i;

	load(mod, key);
	load(rr, key + 8 * W);
	n0inv = bn_n0inv(mod[0]);
	encode(m, token);
	for (i = 0; i < W; i++) {
		const uint8_t *p = sig + 4 * W - 4 * (i + 1);

		s[i] = (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
	}
	if (bn_geq(s, mod, W))
		return -1;
	memset(one, 0, sizeof(one));
	one[0] = 1;
	bn_montmul(s, s, rr, mod, n0inv, W);
	memcpy(acc, s, sizeof(acc));
	for (i = 0; i < 16; i++)
		bn_montmul(acc, acc, acc, mod, n0inv, W);
	bn_montmul(acc, acc, s, mod, n0inv, W);
	bn_montmul(acc, acc, one, mod, n0inv, W);
	return memcmp(acc, m, sizeof(acc)) ? -1 : 0;
}

int rsa_public(const uint8_t *key, char *out, size_t cap)
{
	static const char b64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	uint8_t blob[4 + 4 + 4 * W + 4 * W + 4 + 1];
	uint32_t mod[W], rr[W], n0inv;
	size_t i, n = 0;

	load(mod, key);
	load(rr, key + 8 * W);
	if (!(mod[0] & 1) || !(mod[W - 1] >> 31) || bn_geq(rr, mod, W) || cap < RSA_PUB)
		return -1;
	n0inv = bn_n0inv(mod[0]);
	memset(blob, 0, sizeof(blob));
	blob[0] = W;
	blob[4] = n0inv;
	blob[5] = n0inv >> 8;
	blob[6] = n0inv >> 16;
	blob[7] = n0inv >> 24;
	memcpy(blob + 8, key, 4 * W);
	memcpy(blob + 8 + 4 * W, key + 8 * W, 4 * W);
	blob[8 + 8 * W] = E & 0xff;
	blob[8 + 8 * W + 1] = E >> 8 & 0xff;
	blob[8 + 8 * W + 2] = E >> 16;
	for (i = 0; i < sizeof(blob) - 1; i += 3) {
		uint32_t v = blob[i] << 16 | blob[i + 1] << 8 | blob[i + 2];
		int left = sizeof(blob) - 1 - i;

		out[n++] = b64[v >> 18];
		out[n++] = b64[v >> 12 & 63];
		out[n++] = left > 1 ? b64[v >> 6 & 63] : '=';
		out[n++] = left > 2 ? b64[v & 63] : '=';
	}
	snprintf(out + n, cap - n, " mmi3g@adblink");
	return 0;
}
