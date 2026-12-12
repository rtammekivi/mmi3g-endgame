#include "aa.h"
#include "pb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <time.h>

#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/error.h"
#include "mbedtls/pk.h"
#include "mbedtls/ssl.h"
#include "mbedtls/x509_crt.h"

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

struct q {
	uint8_t *p;
	size_t len, off, cap;
};

static void q_put(struct q *q, const void *p, size_t n)
{
	if (q->len + n > q->cap) {
		q->cap = (q->len + n) * 2;
		q->p = realloc(q->p, q->cap);
	}
	memcpy(q->p + q->len, p, n);
	q->len += n;
}

struct phone {
	struct q in;
	struct q tls_in;
	struct q tls_out;
	mbedtls_ssl_context ssl;
	mbedtls_ssl_config conf;
	mbedtls_ctr_drbg_context drbg;
	mbedtls_entropy_context entropy;
	mbedtls_x509_crt cert;
	mbedtls_pk_context key;
	int encrypted;
	int got_version, got_auth, got_discovery, got_open, got_setup, acks;
	int video_channel_seen;
	uint8_t rx[1 << 17];
	size_t rx_len;
} phone;

static struct aa_session *hu;
static size_t video_bytes;
static uint8_t video_last[64];

static uint64_t now_us(void *ctx)
{
	struct timespec ts;

	(void)ctx;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static int entropy(void *ctx, uint8_t *buf, size_t len)
{
	(void)ctx;
	return getrandom(buf, len, 0) == (ssize_t)len ? 0 : -1;
}

static void log_cb(void *ctx, const char *msg)
{
	(void)ctx;
	printf("  hu: %s\n", msg);
}

static int hu_send(void *ctx, const uint8_t *p, size_t n)
{
	(void)ctx;
	q_put(&phone.in, p, n);
	return (int)n;
}

static void video_cb(void *ctx, const uint8_t *p, size_t n, uint64_t ts)
{
	(void)ctx;
	(void)ts;
	video_bytes += n;
	memcpy(video_last, p, n < 64 ? n : 64);
}

static int p_bio_send(void *ctx, const unsigned char *p, size_t n)
{
	(void)ctx;
	q_put(&phone.tls_out, p, n);
	return (int)n;
}

static int p_bio_recv(void *ctx, unsigned char *p, size_t n)
{
	size_t avail = phone.tls_in.len - phone.tls_in.off;

	(void)ctx;
	if (!avail)
		return MBEDTLS_ERR_SSL_WANT_READ;
	if (n > avail)
		n = avail;
	memcpy(p, phone.tls_in.p + phone.tls_in.off, n);
	phone.tls_in.off += n;
	return (int)n;
}

static int p_entropy(void *ctx, unsigned char *out, size_t len, size_t *olen)
{
	(void)ctx;
	*olen = len;
	return getrandom(out, len, 0) == (ssize_t)len ? 0 : MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
}

static void p_frames(int ch, int flags_base, const uint8_t *msg, size_t total, size_t maxchunk)
{
	size_t off = 0;

	while (off < total) {
		size_t chunk = total - off > maxchunk ? maxchunk : total - off;
		int flags = flags_base | (off == 0 ? 1 : 0) | (off + chunk == total ? 2 : 0);
		const uint8_t *pl = msg + off;
		size_t pn = chunk;
		uint8_t hdr[8];
		size_t hl = 4;

		if (phone.encrypted) {
			flags |= 8;
			phone.tls_out.len = 0;
			if (mbedtls_ssl_write(&phone.ssl, pl, chunk) != (int)chunk) {
				printf("phone ssl_write failed\n");
				exit(1);
			}
			pl = phone.tls_out.p;
			pn = phone.tls_out.len;
		}
		hdr[0] = ch;
		hdr[1] = flags;
		hdr[2] = pn >> 8;
		hdr[3] = pn;
		if ((flags & 3) == 1) {
			hdr[4] = total >> 24;
			hdr[5] = total >> 16;
			hdr[6] = total >> 8;
			hdr[7] = total;
			hl = 8;
		}
		{
			uint8_t *f = malloc(hl + pn);

			memcpy(f, hdr, hl);
			memcpy(f + hl, pl, pn);
			if (aa_feed(hu, f, hl + pn) < 0) {
				printf("hu aa_feed failed\n");
				exit(1);
			}
			free(f);
		}
		off += chunk;
	}
}

static void p_send(int ch, int control, int id, const uint8_t *payload, size_t n, size_t maxchunk)
{
	uint8_t *m = malloc(n + 2);

	m[0] = id >> 8;
	m[1] = id;
	memcpy(m + 2, payload, n);
	p_frames(ch, control ? 4 : 0, m, n + 2, maxchunk);
	free(m);
}

static void p_handshake(void)
{
	int rc;

	phone.tls_out.len = 0;
	rc = mbedtls_ssl_handshake(&phone.ssl);
	if (phone.tls_out.len) {
		int saved = phone.encrypted;

		phone.encrypted = 0;
		{
			struct q copy = phone.tls_out;
			uint8_t *dup = malloc(copy.len);

			memcpy(dup, copy.p, copy.len);
			p_send(0, 0, 3, dup, copy.len, 0x4000);
			free(dup);
		}
		phone.encrypted = saved;
	}
	if (rc && rc != MBEDTLS_ERR_SSL_WANT_READ && rc != MBEDTLS_ERR_SSL_WANT_WRITE) {
		char e[128];

		mbedtls_strerror(rc, e, sizeof(e));
		printf("phone handshake error %s\n", e);
		exit(1);
	}
}

static void p_message(int ch, int flags, const uint8_t *m, size_t n)
{
	int id = m[0] << 8 | m[1];
	uint8_t b[64];
	pbw w;

	m += 2;
	n -= 2;
	printf("  phone <- ch%d flags%x id 0x%04x len %zu\n", ch, flags, id, n);
	if (ch == 0 && id == 1) {
		uint8_t r[6] = { 0, 1, 0, 1, 0, 0 };

		phone.got_version = 1;
		p_send(0, 0, 2, r, 6, 0x4000);
	} else if (ch == 0 && id == 3) {
		q_put(&phone.tls_in, m, n);
		p_handshake();
	} else if (ch == 0 && id == 4) {
		phone.got_auth = 1;
		phone.encrypted = 1;
		pbw_init(&w, b, sizeof(b));
		pbw_str(&w, 4, "Test Phone");
		p_send(0, 0, 5, w.buf, w.len, 0x4000);
	} else if (ch == 0 && id == 6) {
		pbr r;
		pbf f;

		phone.got_discovery = 1;
		pbr_init(&r, m, n);
		while (pbr_next(&r, &f) > 0) {
			uint64_t cid;

			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == 3)
				phone.video_channel_seen = 1;
		}
		pbw_init(&w, b, sizeof(b));
		pbw_int(&w, 1, 0);
		pbw_int(&w, 2, 3);
		p_send(3, 1, 7, w.buf, w.len, 0x4000);
	} else if (ch == 3 && id == 8) {
		phone.got_open = 1;
		pbw_init(&w, b, sizeof(b));
		pbw_uint(&w, 1, 0);
		p_send(3, 0, 0x8000, w.buf, w.len, 0x4000);
	} else if (ch == 3 && id == 0x8003) {
		phone.got_setup = 1;
		pbw_init(&w, b, sizeof(b));
		pbw_int(&w, 1, 7);
		pbw_uint(&w, 2, 0);
		p_send(3, 0, 0x8001, w.buf, w.len, 0x4000);
		{
			size_t vn = 40000, i;
			uint8_t *v = malloc(vn + 8);

			memset(v, 0, 8);
			for (i = 0; i < vn; i++)
				v[8 + i] = (uint8_t)(i * 7);
			v[8] = 0;
			v[9] = 0;
			v[10] = 0;
			v[11] = 1;
			p_send(3, 0, 0x0000, v, vn + 8, 0x4000);
			free(v);
		}
	} else if (ch == 3 && id == 0x8004) {
		phone.acks++;
	}
}

static void p_pump(void)
{
	while (phone.in.len - phone.in.off >= 4) {
		uint8_t *p = phone.in.p + phone.in.off;
		int ch = p[0], flags = p[1];
		size_t hl = (flags & 3) == 1 ? 8 : 4;
		size_t fl = (size_t)p[2] << 8 | p[3];

		if (phone.in.len - phone.in.off < hl + fl)
			break;
		phone.in.off += hl + fl;
		if (flags & 1)
			phone.rx_len = 0;
		if (flags & 8) {
			int rc;

			q_put(&phone.tls_in, p + hl, fl);
			while ((rc = mbedtls_ssl_read(&phone.ssl, phone.rx + phone.rx_len,
						      sizeof(phone.rx) - phone.rx_len)) > 0)
				phone.rx_len += rc;
		} else {
			memcpy(phone.rx + phone.rx_len, p + hl, fl);
			phone.rx_len += fl;
		}
		if (flags & 2)
			p_message(ch, flags, phone.rx, phone.rx_len);
	}
}

int main(void)
{
	struct aa_config cfg = { "MMI 3G", "test", 0, 140, 0, 0, 0, 800, 480, 1 };
	struct aa_io io;
	int rc, i;

	mbedtls_ssl_init(&phone.ssl);
	mbedtls_ssl_config_init(&phone.conf);
	mbedtls_ctr_drbg_init(&phone.drbg);
	mbedtls_entropy_init(&phone.entropy);
	mbedtls_x509_crt_init(&phone.cert);
	mbedtls_pk_init(&phone.key);
	mbedtls_entropy_add_source(&phone.entropy, p_entropy, NULL, 32, MBEDTLS_ENTROPY_SOURCE_STRONG);
	mbedtls_ctr_drbg_seed(&phone.drbg, mbedtls_entropy_func, &phone.entropy, NULL, 0);
	mbedtls_x509_crt_parse(&phone.cert, (const unsigned char *)aa_hu_cert, strlen(aa_hu_cert) + 1);
	mbedtls_pk_parse_key(&phone.key, (const unsigned char *)aa_hu_key, strlen(aa_hu_key) + 1, NULL, 0,
			     mbedtls_ctr_drbg_random, &phone.drbg);
	mbedtls_ssl_config_defaults(&phone.conf, MBEDTLS_SSL_IS_SERVER, MBEDTLS_SSL_TRANSPORT_STREAM,
				    MBEDTLS_SSL_PRESET_DEFAULT);
	mbedtls_ssl_conf_rng(&phone.conf, mbedtls_ctr_drbg_random, &phone.drbg);
	mbedtls_ssl_conf_authmode(&phone.conf, MBEDTLS_SSL_VERIFY_OPTIONAL);
	mbedtls_ssl_conf_ca_chain(&phone.conf, &phone.cert, NULL);
	mbedtls_ssl_conf_own_cert(&phone.conf, &phone.cert, &phone.key);
	mbedtls_ssl_setup(&phone.ssl, &phone.conf);
	mbedtls_ssl_set_bio(&phone.ssl, NULL, p_bio_send, p_bio_recv, NULL);

	memset(&io, 0, sizeof(io));
	io.send = hu_send;
	io.video = video_cb;
	io.log = log_cb;
	io.now_us = now_us;
	io.entropy = entropy;
	hu = aa_new(&cfg, &io, aa_hu_cert, aa_hu_key);
	if (!hu || aa_start(hu) < 0) {
		printf("hu init failed\n");
		return 1;
	}
	for (i = 0; i < 100 && phone.in.off < phone.in.len; i++)
		p_pump();

	rc = phone.got_version && phone.got_auth && phone.got_discovery && phone.video_channel_seen &&
	     phone.got_open && phone.got_setup && phone.acks == 1 && video_bytes == 40000 && video_last[3] == 1 &&
	     mbedtls_ssl_get_peer_cert(&phone.ssl) != NULL;
	printf("version=%d auth=%d discovery=%d video_desc=%d open=%d setup=%d acks=%d video_bytes=%zu "
	       "client_cert=%d\n",
	       phone.got_version, phone.got_auth, phone.got_discovery, phone.video_channel_seen, phone.got_open,
	       phone.got_setup, phone.acks, video_bytes, mbedtls_ssl_get_peer_cert(&phone.ssl) != NULL);
	printf("%s\n", rc ? "PASS" : "FAIL");
	aa_free(hu);
	return rc ? 0 : 1;
}
