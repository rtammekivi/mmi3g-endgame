#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "adb.h"

#define A_CNXN 0x4e584e43
#define A_AUTH 0x48545541

static struct pool pool;
static uint8_t sent[4096];
static size_t nsent;
static char dir[200], devpath[256];
static uint8_t devkey[RSA_KEY];
static char devpub[RSA_PUB];
static int failed;

void logmsg(const char *fmt, ...)
{
	(void)fmt;
}

void own_fd(int fd, int nonblock)
{
	(void)fd;
	(void)nonblock;
}

static void check(int ok, const char *what)
{
	if (!ok) {
		printf("FAIL %s\n", what);
		failed = 1;
	}
}

static int t_send(void *ctx, const void *p, size_t n)
{
	(void)ctx;
	if (nsent + n <= sizeof(sent)) {
		memcpy(sent + nsent, p, n);
		nsent += n;
	}
	return (int)n;
}

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

static uint32_t get32(const uint8_t *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static int tell(struct adb *a, uint32_t cmd, uint32_t arg0, const void *data, size_t n)
{
	uint8_t m[ADB_HEADER + 64];

	memset(m, 0, sizeof(m));
	put32(m, cmd);
	put32(m + 4, arg0);
	put32(m + 8, 4096);
	put32(m + 12, n);
	put32(m + 20, cmd ^ 0xffffffff);
	memcpy(m + ADB_HEADER, data, n);
	nsent = 0;
	return adb_feed(a, m, ADB_HEADER + n);
}

static void save(const char *path, const void *data, size_t n)
{
	FILE *f = fopen(path, "wb");

	if (!f || fwrite(data, 1, n, f) != n) {
		printf("FAIL cannot write %s\n", path);
		exit(1);
	}
	fclose(f);
}

static void session(int knows_device, int allows, char *trail)
{
	struct adb_ops ops;
	struct adb *a;
	uint8_t token[20];
	int turns;

	memset(&ops, 0, sizeof(ops));
	ops.mps = 512;
	ops.pubkey = auth_begin();
	ops.send = t_send;
	ops.sign = auth_sign;
	a = adb_new(&ops, NULL, 0);
	*trail = 0;
	for (turns = 0; turns < 6 && !adb_online(a); turns++) {
		const uint8_t *body = sent + ADB_HEADER;

		pool_random(&pool, token, sizeof(token));
		if (tell(a, A_AUTH, 1, token, sizeof(token)) < 0 || nsent < ADB_HEADER || get32(sent) != A_AUTH) {
			strcat(trail, "?");
			break;
		}
		if (get32(sent + 4) == 2 && get32(sent + 12) == 256) {
			int by_device = rsa_verify_sha1(devkey, token, body) == 0;

			strcat(trail, by_device ? "d" : "x");
			if (by_device && knows_device)
				tell(a, A_CNXN, 0x01000001, "device::", 9);
		} else if (get32(sent + 4) == 3) {
			strcat(trail, !strcmp((const char *)body, devpub) ? "D" : "X");
			if (!allows)
				break;
			tell(a, A_CNXN, 0x01000001, "device::", 9);
		} else {
			strcat(trail, "?");
		}
	}
	if (adb_online(a)) {
		auth_accepted();
		strcat(trail, "+");
	}
	adb_free(a);
}

static void expect(const char *name, int knows_device, int allows, const char *want)
{
	char trail[32];

	session(knows_device, allows, trail);
	if (strcmp(trail, want)) {
		printf("FAIL %s: %s, want %s\n", name, trail, want);
		failed = 1;
	}
}

static void make(uint8_t *key, char *pub)
{
	uint8_t token[20], sig[256];
	unsigned tried, tested;

	check(rsa_generate(key, pool_random, &pool, &tried, &tested) == 0, "a key is made");
	pool_random(&pool, token, sizeof(token));
	check(rsa_sign_sha1(key, token, sizeof(token), sig) == 256, "the new key signs");
	check(rsa_verify_sha1(key, token, sig) == 0, "its signature holds");
	sig[100] ^= 4;
	check(rsa_verify_sha1(key, token, sig) < 0, "a changed signature does not hold");
	check(rsa_public(key, pub, RSA_PUB) == 0 && strlen(pub) == 714, "its public key is written out");
	printf("key made: %u numbers tried, %u prime tests\n", tried, tested);
}

int main(int argc, char **argv)
{
	static const char hex[] = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
	struct sha256 s;
	uint8_t h[32];
	char text[65], sources[200];
	int i;

	snprintf(dir, sizeof(dir), "%s", argc > 1 ? argv[1] : ".");
	snprintf(devpath, sizeof(devpath), "%s/key_test.device", dir);
	unlink(devpath);

	sha256_init(&s);
	sha256_update(&s, "abc", 3);
	sha256_final(&s, h);
	for (i = 0; i < 32; i++)
		sprintf(text + 2 * i, "%02x", h[i]);
	check(!strcmp(text, hex), "sha256 of abc");

	pool_seed(&pool, sources, sizeof(sources));
	make(devkey, devpub);

	check(auth_start(devpath) == 1 && !auth_ready(), "no key at first");
	save(devpath, devkey, RSA_KEY - 1);
	check(!auth_is_key(devpath), "a short file is no key");
	check(!auth_refresh(), "a short file is not loaded");
	save(devpath, devkey, RSA_KEY);
	check(auth_is_key(devpath), "the device key file is a key");
	check(auth_refresh(), "the device key is found once it is written");
	expect("device key known", 1, 0, "d+");
	expect("device key unknown", 0, 0, "dD");
	expect("device key unknown, allowed", 0, 1, "dD+");

	check(auth_start(devpath) == 0 && auth_ready(), "the device key at start");
	expect("device key known after a restart", 1, 0, "d+");

	unlink(devpath);
	check(auth_start(devpath) == 1 && !auth_ready(), "no key again");

	printf(failed ? "key_test FAILED\n" : "key_test ok\n");
	return failed;
}
