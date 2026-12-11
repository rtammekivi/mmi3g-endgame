#ifndef ADB_H
#define ADB_H

#include <stddef.h>
#include <stdint.h>

#define ADB_HEADER 24
#define ADB_MAXDATA 16384

struct adb_ops {
	void *ctx;
	unsigned mps;
	const char *pubkey;
	int (*send)(void *ctx, const void *p, size_t n);
	int (*sign)(void *ctx, const uint8_t *token, size_t n, uint8_t *sig);
	int (*open)(void *ctx, const char *dest);
	int (*read)(void *ctx, int h, void *buf, size_t n);
	int (*write)(void *ctx, int h, const void *p, size_t n);
	void (*stop)(void *ctx, int h);
	void (*reap)(void *ctx, int h);
	void (*log)(void *ctx, const char *msg);
};

enum { ADB_SVC_PTY, ADB_SVC_SH, ADB_SVC_TCP };

struct adb_service {
	int port;
	int kind;
	int target;
	char spec[16];
};

struct adb;

struct adb *adb_new(const struct adb_ops *ops, const char *const *reverse, int nreverse);
int adb_start(struct adb *a);
size_t adb_want(struct adb *a);
int adb_feed(struct adb *a, const uint8_t *p, size_t n);
int adb_online(struct adb *a);
void adb_disconnect(struct adb *a);
void adb_free(struct adb *a);

int adb_service_parse(struct adb_service *s, const char *arg);
const struct adb_service *adb_service_find(const struct adb_service *s, int n, const char *dest);

int rsa_sign_sha1(const uint8_t *key, const uint8_t *token, size_t n, uint8_t *sig);

#endif
