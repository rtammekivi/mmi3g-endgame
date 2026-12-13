#include <stdio.h>
#include <string.h>
#include <time.h>

#include "mbedtls/chachapoly.h"
#include "mbedtls/gcm.h"

#define BLOCK 16384
#define GCM_SUM 0xb16824d9u
#define CHACHA_SUM 0x98e88a61u

static unsigned char in[BLOCK], out[BLOCK], back[BLOCK];

static unsigned long long now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (unsigned long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static unsigned sum(const unsigned char *p, size_t n, unsigned s)
{
	while (n--)
		s = s * 31 + *p++;
	return s;
}

static void report(const char *name, unsigned got, unsigned want, int same, unsigned long blocks, unsigned long long ms)
{
	printf("%s: %s (sum %08x), %lu KB/s, %lu us per KB\n", name, got == want && same ? "ok" : "FAILED", got,
	       ms ? (unsigned long)(blocks * (BLOCK / 1024) * 1000 / ms) : 0,
	       blocks ? (unsigned long)(ms * 1000 / (blocks * (BLOCK / 1024))) : 0);
}

int main(void)
{
	unsigned char key[32], iv[12], ad[13], tag[16], tag2[16];
	mbedtls_chachapoly_context c;
	mbedtls_gcm_context g;
	unsigned long long t;
	unsigned long n;
	unsigned s;
	int i, same;

	for (i = 0; i < BLOCK; i++)
		in[i] = (unsigned char)(i * 7 + 3);
	for (i = 0; i < 32; i++)
		key[i] = (unsigned char)i;
	for (i = 0; i < 12; i++)
		iv[i] = (unsigned char)(0xa0 + i);
	for (i = 0; i < 13; i++)
		ad[i] = (unsigned char)(0x40 + i);

	mbedtls_gcm_init(&g);
	mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 128);
	mbedtls_gcm_crypt_and_tag(&g, MBEDTLS_GCM_ENCRYPT, BLOCK, iv, 12, ad, 13, in, out, 16, tag);
	s = sum(tag, 16, sum(out, BLOCK, 0));
	same = !mbedtls_gcm_auth_decrypt(&g, BLOCK, iv, 12, ad, 13, tag, 16, out, back) && !memcmp(in, back, BLOCK);
	for (n = 0, t = now_ms(); now_ms() - t < 2000; n++)
		mbedtls_gcm_crypt_and_tag(&g, MBEDTLS_GCM_DECRYPT, BLOCK, iv, 12, ad, 13, out, back, 16, tag2);
	report("AES-128-GCM", s, GCM_SUM, same, n, now_ms() - t);

	mbedtls_chachapoly_init(&c);
	mbedtls_chachapoly_setkey(&c, key);
	mbedtls_chachapoly_encrypt_and_tag(&c, BLOCK, iv, ad, 13, in, out, tag);
	s = sum(tag, 16, sum(out, BLOCK, 0));
	same = !mbedtls_chachapoly_auth_decrypt(&c, BLOCK, iv, ad, 13, tag, out, back) && !memcmp(in, back, BLOCK);
	for (n = 0, t = now_ms(); now_ms() - t < 2000; n++)
		mbedtls_chachapoly_auth_decrypt(&c, BLOCK, iv, ad, 13, tag, out, back);
	report("ChaCha20-Poly1305", s, CHACHA_SUM, same, n, now_ms() - t);
	return 0;
}
