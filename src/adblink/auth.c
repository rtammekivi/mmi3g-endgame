#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "adb.h"

enum { AUTH_NONE, AUTH_DEVICE, AUTH_EFS, AUTH_PUBLIC };

struct key {
	const char *path;
	int loaded, bad;
	uint8_t rsa[RSA_KEY];
	char pub[RSA_PUB];
};

static struct key device, efs;
static char offer[256];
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

static const struct key *shown(void)
{
	return device.loaded ? &device : &efs;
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
	return device.loaded || efs.loaded;
}

int auth_refresh(void)
{
	load(&device);
	return auth_ready();
}

int auth_start(const char *devpath, const char *efspath)
{
	memset(&device, 0, sizeof(device));
	memset(&efs, 0, sizeof(efs));
	device.path = *devpath ? devpath : NULL;
	efs.path = *efspath ? efspath : NULL;
	snprintf(offer, sizeof(offer), "%s_offer", devpath);
	load(&efs);
	load(&device);
	if (!auth_ready())
		logmsg("no key in %s or %s yet: phones wait for the first one", devpath, efspath);
	return device.path && !device.loaded;
}

const char *auth_begin(void)
{
	load(&device);
	step = AUTH_NONE;
	return shown()->pub;
}

int auth_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig)
{
	const struct key *k = NULL;
	int len;

	(void)ctx;
	if (step == AUTH_NONE && device.loaded) {
		step = AUTH_DEVICE;
		k = &device;
	} else if (step == AUTH_DEVICE && efs.loaded && unlink(offer) == 0) {
		logmsg("auth: the phone does not know the device key, %s asks to offer it: %s is not tried", offer,
		       efs.path);
	} else if (step <= AUTH_DEVICE && efs.loaded) {
		step = AUTH_EFS;
		k = &efs;
	}
	if (k) {
		logmsg("auth: signing with %s", k->path);
		len = rsa_sign_sha1(k->rsa, token, n, sig);
		if (len > 0)
			return len;
	}
	step = AUTH_PUBLIC;
	logmsg("auth: the phone gets the public key of %s", shown()->path);
	return 0;
}

void auth_accepted(void)
{
	switch (step) {
	case AUTH_DEVICE:
		logmsg("auth: the phone knows the device key %s", device.path);
		if (unlink(offer) == 0)
			logmsg("auth: %s removed, there is nothing to offer", offer);
		break;
	case AUTH_EFS:
		if (device.loaded)
			logmsg("auth: the phone knows %s, not the device key: touch %s and plug it in again to offer it",
			       efs.path, offer);
		else
			logmsg("auth: the phone knows %s, there is no device key yet", efs.path);
		break;
	case AUTH_PUBLIC:
		logmsg("auth: the phone allowed the public key of %s", shown()->path);
		if (device.loaded)
			unlink(offer);
		break;
	default:
		logmsg("auth: the phone asked for no key");
	}
}
