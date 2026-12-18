#ifndef ADB_H
#define ADB_H

#include <stddef.h>
#include <stdint.h>

#define ADB_HEADER 24
#define ADB_MAXDATA 262144

struct adb_ops {
	void *ctx;
	unsigned mps;
	const char *pubkey;
	int (*send)(void *ctx, const void *p, size_t n);
	int (*sign)(void *ctx, const uint8_t *token, size_t n, uint8_t *sig);
	int (*open)(void *ctx, const char *dest, int *rfd, int *wfd);
	void (*shut)(void *ctx, int h);
	void (*stop)(void *ctx, int h);
	void (*reap)(void *ctx, int h);
	void (*log)(void *ctx, const char *msg);
};

enum { ADB_SVC_PTY, ADB_SVC_SH, ADB_SVC_TCP, ADB_SVC_XFER };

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
int adb_connect(struct adb *a, const char *dest, int h, int rfd, int wfd);
void adb_disconnect(struct adb *a);
void adb_free(struct adb *a);

int adb_service_parse(struct adb_service *s, const char *arg);
const struct adb_service *adb_service_find(const struct adb_service *s, int n, const char *dest);

void logmsg(const char *fmt, ...);
void sdlog_add(const char *line, int n);
void sdlog_start(void (*fn)(void));
void own_fd(int fd, int nonblock);
void chan_services(const struct adb_service *s, int n);
int chan_open(void *ctx, const char *dest, int *rfd, int *wfd);
int chan_socket(int sock);
void chan_shut(void *ctx, int h);
void chan_stop(void *ctx, int h);
void chan_reap(void *ctx, int h);

#define RSA_WORDS 64
#define RSA_KEY (12 * RSA_WORDS)
#define RSA_PUB 720

int rsa_sign_sha1(const uint8_t *key, const uint8_t *token, size_t n, uint8_t *sig);
int rsa_verify_sha1(const uint8_t *key, const uint8_t *token, const uint8_t *sig);
int rsa_public(const uint8_t *key, char *out, size_t cap);
int rsa_generate(uint8_t *key, void (*random)(void *ctx, uint8_t *p, size_t n), void *ctx, unsigned *tried,
		 unsigned *tested);

int auth_start(const char *device, const char *efs);
int auth_ready(void);
int auth_refresh(void);
const char *auth_begin(void);
int auth_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig);
void auth_accepted(void);
int auth_is_key(const char *path);

uint32_t bn_n0inv(uint32_t n0);
int bn_geq(const uint32_t *a, const uint32_t *b, int k);
void bn_sub(uint32_t *a, const uint32_t *b, int k);
void bn_montmul(uint32_t *r, const uint32_t *a, const uint32_t *b, const uint32_t *n, uint32_t n0inv, int k);

struct sha256 {
	uint32_t h[8];
	uint32_t len;
	uint32_t fill;
	uint8_t buf[64];
};

void sha256_init(struct sha256 *s);
void sha256_update(struct sha256 *s, const void *data, size_t n);
void sha256_final(struct sha256 *s, uint8_t *out);

struct pool {
	uint8_t state[32];
	uint32_t count;
};

void pool_mix(struct pool *p, const void *data, size_t n);
void pool_seed(struct pool *p, char *sources, size_t cap);
void pool_random(void *pool, uint8_t *out, size_t n);

void cksum_init(void);
uint32_t cksum_update(uint32_t crc, const void *p, size_t n);
uint32_t cksum_final(uint32_t crc, uint32_t len);

#endif
