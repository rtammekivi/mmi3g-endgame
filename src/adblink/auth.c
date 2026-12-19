#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "adb.h"

enum { AUTH_NONE, AUTH_DEVICE, AUTH_PUBLIC };

struct key {
	const char *path;
	int loaded, bad;
	uint8_t rsa[RSA_KEY];
	char pub[RSA_PUB];
};

static struct key device;
static int step;

static int load(struct key *k)
{
	uint8_t b[RSA_KEY + 1];
	int fd, n;

	if (k->loaded || !k->path)
		return k->loaded;
	fd = open(k->path, O_RDONLY);
	if (fd < 0)
		return 0;
	n = read(fd, b, sizeof(b));
	close(fd);
	if (n == RSA_KEY && rsa_public(b, k->pub, sizeof(k->pub)) == 0) {
		memcpy(k->rsa, b, RSA_KEY);
		k->loaded = 1;
		logmsg("key %s loaded", k->path);
	} else if (!k->bad) {
		k->bad = 1;
		logmsg("key %s: not a key, %d bytes read", k->path, n);
	}
	memset(b, 0, sizeof(b));
	return k->loaded;
}

int auth_is_key(const char *path)
{
	static struct key k;

	memset(&k, 0, sizeof(k));
	k.path = path;
	k.bad = 1;
	return load(&k);
}

int auth_ready(void)
{
	return device.loaded;
}

int auth_refresh(void)
{
	return load(&device);
}

int auth_start(const char *path)
{
	memset(&device, 0, sizeof(device));
	device.path = path;
	if (!load(&device))
		logmsg("no key in %s yet: phones wait for it", path);
	return !device.loaded;
}

const char *auth_begin(void)
{
	load(&device);
	step = AUTH_NONE;
	return device.pub;
}

int auth_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig)
{
	int len;

	(void)ctx;
	if (step == AUTH_NONE && device.loaded) {
		step = AUTH_DEVICE;
		logmsg("auth: signing with %s", device.path);
		len = rsa_sign_sha1(device.rsa, token, n, sig);
		if (len > 0)
			return len;
	}
	step = AUTH_PUBLIC;
	logmsg("auth: the phone gets the public key of %s", device.path);
	return 0;
}

void auth_accepted(void)
{
	switch (step) {
	case AUTH_DEVICE:
		logmsg("auth: the phone knows the device key %s", device.path);
		break;
	case AUTH_PUBLIC:
		logmsg("auth: the phone allowed the public key of %s", device.path);
		break;
	default:
		logmsg("auth: the phone asked for no key");
	}
}
