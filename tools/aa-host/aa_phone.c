#include "pb.h"

#include <arpa/inet.h>
#include <math.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/error.h"
#include "mbedtls/pk.h"
#include "mbedtls/ssl.h"
#include "mbedtls/x509_crt.h"

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

enum { CH_CONTROL = 0, CH_INPUT = 1, CH_VIDEO = 3, CH_MEDIA = 4, CH_SPEECH = 5, CH_SYSTEM = 6, CH_MIC = 7, CH_NAV = 9, CH_STATUS = 10, NCH = 12 };
enum { KEY_TOGGLE = 0x55, KEY_NEXT = 0x57, KEY_PREV = 0x58, KEY_PLAY = 0x7e, KEY_PAUSE = 0x7f };
enum { LEAD_MS = 300, CHUNK_MS = 20, AMP = 8192, VIDEO_FPS = 30, VIDEO_UNACKED = 4 };

struct q {
	uint8_t *p;
	size_t len, off, cap;
};

struct stream {
	int on, setup, session;
	int rate, voices;
	double hz, start, dur;
	uint64_t sent;
};

static struct {
	int fd, encrypted, running, opened[NCH];
	struct q in, tls_in, tls_out;
	uint8_t rx[1 << 17];
	size_t rx_len;
	mbedtls_ssl_context ssl;
	mbedtls_ssl_config conf;
	mbedtls_ctr_drbg_context drbg;
	mbedtls_entropy_context entropy;
	mbedtls_x509_crt cert;
	mbedtls_pk_context key;
	int pings;
	double g0, h0, gl, hl, last_gt;
	struct stream st[NCH];
	int session_ids;
	int mic_open;
	double mic_close_at;
	int16_t *mic;
	size_t mic_n, mic_cap, mic_sec_n;
	int mic_peak;
	unsigned acks[NCH];
	const char *mic_path;
	int verbose;
	int track, resume, told;
	int old_ms, quiet_ms, none_ms;
	uint64_t old_end, quiet_end, none_end;
	double old_hz;
	double pos;
	struct {
		uint8_t *p;
		size_t *au;
		size_t n, next, config;
		int on;
		double due, last, clock;
		unsigned sent;
	} video;
} P;

static const struct {
	const char *title, *artist, *album;
	int seconds;
} tracks[] = {
	{ "Projected Song", "Car Phone", "Emulator Drive", 185 },
	{ "Second Projection", "Other Phone", "Emulator Drive", 240 },
};

enum { TRACKS = sizeof(tracks) / sizeof(tracks[0]) };

static double host_s(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

static double gt(void)
{
	double r = 1, t;

	if (!P.pings)
		return 0;
	if (P.hl > P.h0 + 0.5)
		r = (P.gl - P.g0) / (P.hl - P.h0);
	t = P.gl + (host_s() - P.hl) * r;
	if (t < P.last_gt)
		t = P.last_gt;
	P.last_gt = t;
	return t;
}

static void say(const char *fmt, ...)
{
	va_list ap;

	printf("[%8.3f] ", gt());
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	printf("\n");
	fflush(stdout);
}

static void q_put(struct q *q, const void *p, size_t n)
{
	if (q->len + n > q->cap) {
		q->cap = (q->len + n) * 2;
		q->p = realloc(q->p, q->cap);
	}
	memcpy(q->p + q->len, p, n);
	q->len += n;
}

static void put_all(const uint8_t *p, size_t n)
{
	while (n) {
		ssize_t w = send(P.fd, p, n, MSG_NOSIGNAL);

		if (w <= 0) {
			say("connection lost");
			exit(1);
		}
		p += w;
		n -= (size_t)w;
	}
}

static int bio_send(void *ctx, const unsigned char *p, size_t n)
{
	(void)ctx;
	q_put(&P.tls_out, p, n);
	return (int)n;
}

static int bio_recv(void *ctx, unsigned char *p, size_t n)
{
	size_t avail = P.tls_in.len - P.tls_in.off;

	(void)ctx;
	if (!avail)
		return MBEDTLS_ERR_SSL_WANT_READ;
	if (n > avail)
		n = avail;
	memcpy(p, P.tls_in.p + P.tls_in.off, n);
	P.tls_in.off += n;
	if (P.tls_in.off == P.tls_in.len)
		P.tls_in.off = P.tls_in.len = 0;
	return (int)n;
}

static int entropy_src(void *ctx, unsigned char *out, size_t len, size_t *olen)
{
	(void)ctx;
	*olen = len;
	return getrandom(out, len, 0) == (ssize_t)len ? 0 : MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
}

static void send_frames(int ch, int flags_base, const uint8_t *msg, size_t total)
{
	size_t off = 0;

	while (off < total) {
		size_t chunk = total - off > 0x4000 ? 0x4000 : total - off;
		int flags = flags_base | (off == 0 ? 1 : 0) | (off + chunk == total ? 2 : 0);
		const uint8_t *pl = msg + off;
		size_t pn = chunk, hl = 4;
		uint8_t hdr[8];

		if (P.encrypted) {
			flags |= 8;
			P.tls_out.len = 0;
			if (mbedtls_ssl_write(&P.ssl, pl, chunk) != (int)chunk) {
				say("ssl_write failed");
				exit(1);
			}
			pl = P.tls_out.p;
			pn = P.tls_out.len;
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
		put_all(hdr, hl);
		put_all(pl, pn);
		off += chunk;
	}
}

static void send_msg(int ch, int control, int id, const void *payload, size_t n)
{
	uint8_t *m = malloc(n + 2);

	m[0] = id >> 8;
	m[1] = id;
	memcpy(m + 2, payload, n);
	send_frames(ch, control ? 4 : 0, m, n + 2);
	free(m);
}

static void send_pbw(int ch, int control, int id, pbw *w)
{
	send_msg(ch, control, id, w->buf, w->len);
}

static void handshake(void)
{
	int rc, saved = P.encrypted;

	P.tls_out.len = 0;
	rc = mbedtls_ssl_handshake(&P.ssl);
	if (P.tls_out.len) {
		uint8_t *dup = malloc(P.tls_out.len);
		size_t n = P.tls_out.len;

		memcpy(dup, P.tls_out.p, n);
		P.encrypted = 0;
		send_msg(CH_CONTROL, 0, 3, dup, n);
		P.encrypted = saved;
		free(dup);
	}
	if (rc && rc != MBEDTLS_ERR_SSL_WANT_READ && rc != MBEDTLS_ERR_SSL_WANT_WRITE) {
		char e[128];

		mbedtls_strerror(rc, e, sizeof(e));
		say("tls handshake: %s", e);
		exit(1);
	}
	if (!rc)
		say("tls up: %s", mbedtls_ssl_get_ciphersuite(&P.ssl));
	else if (P.verbose)
		say("tls handshake step, %zu bytes out", P.tls_out.len);
}

static void open_channel(int ch)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, 0);
	pbw_int(&w, 2, ch);
	send_pbw(ch, 1, 7, &w);
}

static void av_setup(int ch)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, 1);
	send_pbw(ch, 0, 0x8000, &w);
}

static void focus(int type)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, type);
	send_pbw(CH_CONTROL, 0, 0x12, &w);
	say("audio focus request %d", type);
}

static void voice(int on)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, on ? 1 : 2);
	send_pbw(CH_CONTROL, 0, 0x11, &w);
	say("voice session %s", on ? "start" : "end");
}

static void mic(int open)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_bool(&w, 1, open);
	send_pbw(CH_MIC, 0, 0x8005, &w);
	P.mic_open = open;
	say("mic %s", open ? "open" : "close");
}

static void stream_start(int ch, double dur, double hz)
{
	struct stream *s = &P.st[ch];
	uint8_t b[16];
	pbw w;

	if (s->on)
		return;
	s->rate = ch == CH_MEDIA ? 48000 : 16000;
	s->voices = ch == CH_MEDIA ? 2 : 1;
	s->hz = hz;
	s->dur = dur;
	s->start = gt();
	s->sent = 0;
	if (ch == CH_MEDIA)
		P.old_end = P.quiet_end = P.none_end = 0;
	s->session = ++P.session_ids;
	s->on = 1;
	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, s->session);
	pbw_uint(&w, 2, 0);
	send_pbw(ch, 0, 0x8001, &w);
	say("channel %d start, %g Hz for %g s", ch, hz, dur);
}

static double track_pos(void)
{
	return P.pos + (P.st[CH_MEDIA].on ? gt() - P.st[CH_MEDIA].start : 0);
}

static void send_status(void)
{
	uint8_t b[64];
	pbw w;

	if (!P.opened[CH_STATUS])
		return;
	P.told = (int)track_pos();
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, P.st[CH_MEDIA].on ? 2 : 3);
	pbw_str(&w, 2, "Emulator Player");
	pbw_uint(&w, 3, P.told);
	send_pbw(CH_STATUS, 0, 0x8001, &w);
}

static void send_track(void)
{
	uint8_t b[256];
	pbw w;

	if (!P.opened[CH_STATUS])
		return;
	pbw_init(&w, b, sizeof(b));
	pbw_str(&w, 1, tracks[P.track].title);
	pbw_str(&w, 2, tracks[P.track].artist);
	pbw_str(&w, 3, tracks[P.track].album);
	pbw_uint(&w, 6, tracks[P.track].seconds);
	send_pbw(CH_STATUS, 0, 0x8003, &w);
	say("track '%s'", tracks[P.track].title);
	send_status();
}

static void stream_stop(int ch)
{
	struct stream *s = &P.st[ch];

	if (!s->on)
		return;
	if (ch == CH_MEDIA)
		P.pos = track_pos();
	s->on = 0;
	if (ch == CH_MEDIA)
		send_status();
	send_msg(ch, 0, 0x8002, "", 0);
	say("channel %d stop after %.2f s, %u acks", ch, (double)s->sent / s->rate, P.acks[ch]);
}

static void stream_pump(int ch)
{
	struct stream *s = &P.st[ch];
	uint64_t want, total = s->dur > 0 ? (uint64_t)(s->dur * s->rate) : UINT64_MAX;
	double now = gt();

	if (!s->on)
		return;
	if (now - s->start + LEAD_MS / 1000.0 <= 0)
		return;
	want = (uint64_t)((now - s->start + LEAD_MS / 1000.0) * s->rate);
	if (want > total)
		want = total;
	while (s->sent + (uint64_t)s->rate * CHUNK_MS / 1000 <= want ||
	       (s->sent < want && want == total)) {
		unsigned n = s->rate * CHUNK_MS / 1000, i, v;
		uint8_t m[8 + 48000 * CHUNK_MS / 1000 * 4];
		uint64_t ts = (uint64_t)((s->start + (double)s->sent / s->rate) * 1e6);

		if (s->sent + n > want)
			n = (unsigned)(want - s->sent);
		for (i = 0; i < 8; i++)
			m[i] = (uint8_t)(ts >> (56 - 8 * i));
		for (i = 0; i < n; i++) {
			uint64_t at = s->sent + i;
			double hz = ch == CH_MEDIA && at < P.old_end ? P.old_hz : s->hz;
			int16_t x = ch == CH_MEDIA && at >= P.old_end && at < P.quiet_end
					    ? 0
					    : (int16_t)lrint(AMP * sin(2 * M_PI * hz * (double)at / s->rate));

			for (v = 0; v < (unsigned)s->voices; v++) {
				m[8 + (i * s->voices + v) * 2] = (uint8_t)x;
				m[8 + (i * s->voices + v) * 2 + 1] = (uint8_t)(x >> 8);
			}
		}
		if (ch != CH_MEDIA || s->sent < P.quiet_end || s->sent >= P.none_end)
			send_msg(ch, 0, 0x0000, m, 8 + n * s->voices * 2);
		s->sent += n;
	}
	if (s->sent >= total)
		stream_stop(ch);
}

static void video_load(const char *path)
{
	FILE *f = fopen(path, "rb");
	size_t len, i, cap = 0;
	int vcl = 1;
	long size;

	if (!f || fseek(f, 0, SEEK_END) || (size = ftell(f)) <= 0) {
		perror(path);
		exit(1);
	}
	rewind(f);
	len = (size_t)size;
	P.video.p = malloc(len);
	if (fread(P.video.p, 1, len, f) != len) {
		perror(path);
		exit(1);
	}
	fclose(f);
	for (i = 0; i + 4 < len; i++) {
		const uint8_t *b = P.video.p + i;
		int type, slice;

		if (b[0] || b[1] || b[2] != 1)
			continue;
		type = b[3] & 0x1f;
		slice = type == 1 || type == 5;
		if (type != 7 && type != 8 && !P.video.config)
			P.video.config = i && !b[-1] ? i - 1 : i;
		if (vcl && (!slice || b[4] & 0x80)) {
			if (P.video.n + 2 > cap) {
				cap = cap ? cap * 2 : 1024;
				P.video.au = realloc(P.video.au, cap * sizeof(*P.video.au));
			}
			P.video.au[P.video.n++] = i && !b[-1] ? i - 1 : i;
			vcl = 0;
		}
		vcl |= slice;
		i += 3;
	}
	if (!P.video.n || !P.video.config) {
		fprintf(stderr, "%s: not an H.264 Annex B stream starting with SPS and PPS\n", path);
		exit(1);
	}
	P.video.au[P.video.n] = len;
	printf("aa-phone: %zu pictures from %s\n", P.video.n, path);
}

static void video_focus(int on)
{
	uint8_t b[16];
	pbw w;

	say("video focus %d", on);
	if (P.video.on) {
		send_msg(CH_VIDEO, 0, 0x8002, "", 0);
		P.video.on = 0;
	}
	if (!on)
		return;
	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, ++P.session_ids);
	pbw_uint(&w, 2, 0);
	send_pbw(CH_VIDEO, 0, 0x8001, &w);
	send_msg(CH_VIDEO, 0, 0x0001, P.video.p, P.video.config);
	P.video.on = 1;
	P.video.next = 0;
	P.video.due = 0;
	P.video.sent = P.acks[CH_VIDEO] = 0;
}

static void video_pump(void)
{
	double now = P.pings < 2 ? host_s() : gt();
	size_t at, n;
	uint8_t *m;
	uint64_t ts;
	int i;

	if (now > P.video.last && now < P.video.last + 1)
		P.video.clock += now - P.video.last;
	P.video.last = now;
	if (P.video.due > now + 1)
		P.video.due = now;
	if (!P.video.on || now < P.video.due || (int)(P.video.sent - P.acks[CH_VIDEO]) >= VIDEO_UNACKED)
		return;
	at = P.video.au[P.video.next];
	n = P.video.au[P.video.next + 1] - at;
	ts = (uint64_t)(P.video.clock * 1e6);
	m = malloc(n + 8);
	for (i = 0; i < 8; i++)
		m[i] = (uint8_t)(ts >> (56 - 8 * i));
	memcpy(m + 8, P.video.p + at, n);
	send_msg(CH_VIDEO, 0, 0x0000, m, n + 8);
	free(m);
	P.video.sent++;
	P.video.next = (P.video.next + 1) % P.video.n;
	P.video.due = P.video.due + 1.0 / VIDEO_FPS > now ? P.video.due + 1.0 / VIDEO_FPS : now;
}

static void play(int on)
{
	if (on == P.st[CH_MEDIA].on)
		return;
	if (on) {
		focus(1);
		stream_start(CH_MEDIA, 0, 600);
		send_status();
	} else {
		stream_stop(CH_MEDIA);
	}
}

static void skip(int by)
{
	P.track = (P.track + by + TRACKS) % TRACKS;
	P.pos = 0;
	P.old_hz = P.st[CH_MEDIA].hz;
	P.st[CH_MEDIA].hz = 600 + 300 * P.track;
	P.st[CH_MEDIA].start = gt() + LEAD_MS / 1000.0;
	P.st[CH_MEDIA].sent = 0;
	P.old_end = (uint64_t)P.old_ms * P.st[CH_MEDIA].rate / 1000;
	P.quiet_end = P.old_end + (uint64_t)P.quiet_ms * P.st[CH_MEDIA].rate / 1000;
	P.none_end = P.quiet_end + (uint64_t)P.none_ms * P.st[CH_MEDIA].rate / 1000;
	send_track();
}

static void key(int code)
{
	say("key 0x%02x", code);
	if (code == KEY_NEXT || code == KEY_PREV)
		skip(code == KEY_NEXT ? 1 : -1);
	else if (code == KEY_PLAY || code == KEY_PAUSE)
		play(code == KEY_PLAY);
	else if (code == KEY_TOGGLE)
		play(!P.st[CH_MEDIA].on);
}

static void input(const uint8_t *m, size_t n)
{
	pbr r, k;
	pbf f, e;
	uint64_t code, down;

	pbr_init(&r, m, n);
	while (pbr_next(&r, &f) > 0) {
		if (f.field != 4 || f.type != PB_LEN)
			continue;
		pbr_init(&k, f.data, f.len);
		while (pbr_next(&k, &e) > 0) {
			code = down = 0;
			pb_find_uint(e.data, e.len, 1, &code);
			pb_find_uint(e.data, e.len, 2, &down);
			if (down)
				key((int)code);
		}
	}
}

static void mic_data(const uint8_t *p, size_t n)
{
	size_t i, k = n / 2;

	if (P.mic_n + k > P.mic_cap) {
		P.mic_cap = (P.mic_n + k) * 2;
		P.mic = realloc(P.mic, P.mic_cap * sizeof(*P.mic));
	}
	for (i = 0; i < k; i++) {
		int16_t x = (int16_t)(p[2 * i] | p[2 * i + 1] << 8);

		P.mic[P.mic_n++] = x;
		if (abs(x) > P.mic_peak)
			P.mic_peak = abs(x);
		if (++P.mic_sec_n == 16000) {
			say("mic: 1 s, peak %d", P.mic_peak);
			P.mic_sec_n = 0;
			P.mic_peak = 0;
		}
	}
}

static void mic_save(void)
{
	uint8_t h[44] = "RIFF....WAVEfmt ";
	uint32_t bytes = (uint32_t)(P.mic_n * 2), v[] = { 36 + bytes, 16, 1 | 1 << 16, 16000, 32000, 2 | 16 << 16 };
	FILE *f;

	if (!P.mic_path || !P.mic_n)
		return;
	memcpy(h + 4, &v[0], 4);
	memcpy(h + 16, &v[1], 4);
	memcpy(h + 20, &v[2], 4);
	memcpy(h + 24, &v[3], 4);
	memcpy(h + 28, &v[4], 4);
	memcpy(h + 32, &v[5], 4);
	memcpy(h + 36, "data", 4);
	memcpy(h + 40, &bytes, 4);
	f = fopen(P.mic_path, "wb");
	if (!f)
		return;
	fwrite(h, 1, sizeof(h), f);
	fwrite(P.mic, 2, P.mic_n, f);
	fclose(f);
	say("mic: %zu samples to %s", P.mic_n, P.mic_path);
}

static void message(int ch, const uint8_t *m, size_t n)
{
	int id = m[0] << 8 | m[1];
	uint64_t v = 0;
	uint8_t b[64];
	pbw w;

	m += 2;
	n -= 2;
	if (ch == CH_CONTROL && id == 1) {
		uint8_t r[6] = { 0, 1, 0, 1, 0, 0 };

		say("version request");
		send_msg(CH_CONTROL, 0, 2, r, 6);
	} else if (ch == CH_CONTROL && id == 3) {
		q_put(&P.tls_in, m, n);
		handshake();
	} else if (ch == CH_CONTROL && id == 4) {
		say("auth complete");
		P.encrypted = 1;
		pbw_init(&w, b, sizeof(b));
		pbw_str(&w, 4, "Emulator Phone");
		send_pbw(CH_CONTROL, 0, 5, &w);
	} else if (ch == CH_CONTROL && id == 6) {
		pbr r, hr;
		pbf f, hf;

		pbr_init(&r, m, n);
		while (pbr_next(&r, &f) > 0) {
			if (f.field == 14)
				say("display name %.*s", (int)f.len, (const char *)f.data);
			if (f.field != 17)
				continue;
			pbr_init(&hr, f.data, f.len);
			while (pbr_next(&hr, &hf) > 0)
				if (hf.field == 1 || hf.field == 2)
					say("car %s %.*s", hf.field == 1 ? "make" : "model", (int)hf.len, (const char *)hf.data);
		}
		pb_find_uint(m, n, 6, &v);
		say("service discovery response, %zu bytes, driver position %d", n, (int)v);
		open_channel(CH_MEDIA);
		open_channel(CH_SPEECH);
		open_channel(CH_SYSTEM);
		open_channel(CH_MIC);
		open_channel(CH_INPUT);
		if (P.video.n)
			open_channel(CH_VIDEO);
		open_channel(CH_NAV);
		open_channel(CH_STATUS);
	} else if (ch == CH_CONTROL && id == 0x0b) {
		double h = host_s();

		pb_find_uint(m, n, 1, &v);
		if (!P.pings) {
			P.g0 = P.gl = v / 1e6;
			P.h0 = P.hl = h;
		} else {
			gt();
			P.gl = v / 1e6;
			P.hl = h;
		}
		P.pings++;
		pbw_init(&w, b, sizeof(b));
		pbw_int(&w, 1, (int64_t)v);
		send_pbw(CH_CONTROL, 0, 0x0c, &w);
	} else if (ch == CH_CONTROL && id == 0x13) {
		pb_find_uint(m, n, 1, &v);
		say("audio focus state %u", (unsigned)v);
		if (v == 3 || v == 5) {
			P.resume = v == 5 && P.st[CH_MEDIA].on;
			play(0);
		} else if (P.resume && (v == 1 || v == 2)) {
			P.resume = 0;
			play(1);
		}
	} else if (ch == CH_CONTROL) {
		say("control 0x%04x, %zu bytes", id, n);
	} else if (id == 8) {
		P.opened[ch] = 1;
		say("channel %d open", ch);
		if (ch == CH_STATUS)
			send_track();
		else if (ch != CH_MIC && ch != CH_INPUT)
			av_setup(ch);
		if (P.opened[CH_MEDIA] && P.opened[CH_SPEECH] && P.opened[CH_SYSTEM] && P.opened[CH_MIC])
			P.running = 1;
	} else if (ch == CH_INPUT && id == 0x8001) {
		input(m, n);
	} else if (id == 0x8003) {
		P.st[ch].setup = 1;
	} else if (id == 0x8004) {
		P.acks[ch]++;
	} else if (ch == CH_VIDEO && id == 0x8008) {
		pb_find_uint(m, n, 1, &v);
		video_focus(v == 1);
	} else if (ch == CH_MIC && id == 0x8006) {
		uint64_t session = 0;

		v = 0;
		pb_find_uint(m, n, 1, &v);
		pb_find_uint(m, n, 2, &session);
		say("mic open response, status %d, session %d", (int)v, (int)session);
	} else if (ch == CH_MIC && id == 0 && n >= 8) {
		mic_data(m + 8, n - 8);
	} else {
		say("channel %d message 0x%04x, %zu bytes", ch, id, n);
	}
}

static void pump(void)
{
	while (P.in.len - P.in.off >= 4) {
		uint8_t *p = P.in.p + P.in.off;
		int ch = p[0], flags = p[1];
		size_t hl = (flags & 3) == 1 ? 8 : 4;
		size_t fl = (size_t)p[2] << 8 | p[3];

		if (P.in.len - P.in.off < hl + fl)
			break;
		P.in.off += hl + fl;
		if (P.verbose && ch != CH_MEDIA && ch != CH_SPEECH && ch != CH_SYSTEM && ch != CH_MIC)
			say("frame ch %d flags 0x%x len %zu", ch, flags, fl);
		if (flags & 1)
			P.rx_len = 0;
		if (flags & 8) {
			int rc;

			q_put(&P.tls_in, p + hl, fl);
			while ((rc = mbedtls_ssl_read(&P.ssl, P.rx + P.rx_len, sizeof(P.rx) - P.rx_len)) > 0)
				P.rx_len += rc;
		} else if (P.rx_len + fl <= sizeof(P.rx)) {
			memcpy(P.rx + P.rx_len, p + hl, fl);
			P.rx_len += fl;
		}
		if ((flags & 2) && P.rx_len >= 2)
			message(ch < NCH ? ch : 0, P.rx, P.rx_len);
	}
	if (P.in.off == P.in.len)
		P.in.off = P.in.len = 0;
}

static int channel_of(const char *name)
{
	return !strcmp(name, "media") ? CH_MEDIA : !strcmp(name, "guide") ? CH_SPEECH :
	       !strcmp(name, "system") ? CH_SYSTEM : -1;
}

static void nav(int event, int metres)
{
	uint8_t buf[128], sub[64], leaf[32];
	pbw w, m, l;

	pbw_init(&w, buf, sizeof(buf));
	pbw_uint(&w, 1, event > 0 ? 1 : 2);
	send_pbw(CH_NAV, 0, 0x8003, &w);
	if (event <= 0)
		return;
	pbw_init(&w, buf, sizeof(buf));
	pbw_str(&w, 1, "Teststrasse");
	pbw_uint(&w, 2, 2);
	pbw_uint(&w, 3, event);
	send_pbw(CH_NAV, 0, 0x8004, &w);
	pbw_init(&w, buf, sizeof(buf));
	pbw_init(&m, sub, sizeof(sub));
	pbw_init(&l, leaf, sizeof(leaf));
	pbw_uint(&l, 1, metres);
	pbw_msg(&m, 1, &l);
	pbw_uint(&m, 2, metres / 14);
	pbw_msg(&w, 1, &m);
	pbw_init(&m, sub, sizeof(sub));
	pbw_init(&l, leaf, sizeof(leaf));
	pbw_uint(&l, 1, 12500);
	pbw_msg(&m, 1, &l);
	pbw_uint(&m, 3, 900);
	pbw_msg(&w, 2, &m);
	send_pbw(CH_NAV, 0, 0x8007, &w);
}

static int step(const char *cmd, double *until)
{
	char name[16] = "";
	double a = 0, hz = 0;
	int ch;

	sscanf(cmd, "%15[^:]:%lf:%lf", name, &a, &hz);
	say("> %s", cmd);
	if (!strcmp(name, "wait")) {
		*until = gt() + a;
	} else if (!strcmp(name, "focus")) {
		focus((int)a);
	} else if (!strcmp(name, "voice")) {
		voice(a != 0);
	} else if (!strcmp(name, "mic")) {
		mic(1);
		P.mic_close_at = a > 0 ? gt() + a : 0;
	} else if (!strcmp(name, "nav")) {
		nav((int)a, (int)hz);
	} else if (!strcmp(name, "stop")) {
		ch = channel_of(cmd + 5);
		if (ch >= 0)
			stream_stop(ch);
	} else if (!strcmp(name, "play") || !strcmp(name, "pause")) {
		play(name[1] == 'l');
	} else if (!strcmp(name, "next") || !strcmp(name, "prev")) {
		skip(name[0] == 'n' ? 1 : -1);
	} else if (!strcmp(name, "quit")) {
		return 1;
	} else if ((ch = channel_of(name)) >= 0) {
		if (ch == CH_MEDIA && !P.st[ch].on)
			focus(1);
		stream_start(ch, a, hz ? hz : ch == CH_MEDIA ? 600 : 880);
	} else {
		say("unknown step %s", cmd);
	}
	return 0;
}

static int listen_on(int port)
{
	struct sockaddr_in a;
	int s = socket(AF_INET, SOCK_STREAM, 0), c, one = 1;

	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&a, 0, sizeof(a));
	a.sin_family = AF_INET;
	a.sin_port = htons(port);
	if (bind(s, (struct sockaddr *)&a, sizeof(a)) < 0 || listen(s, 1) < 0) {
		perror("listen");
		exit(1);
	}
	printf("aa-phone: waiting for the head unit on port %d\n", port);
	fflush(stdout);
	c = accept(s, NULL, NULL);
	close(s);
	setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
	return c;
}

static void tls_init(void)
{
	mbedtls_ssl_init(&P.ssl);
	mbedtls_ssl_config_init(&P.conf);
	mbedtls_ctr_drbg_init(&P.drbg);
	mbedtls_entropy_init(&P.entropy);
	mbedtls_x509_crt_init(&P.cert);
	mbedtls_pk_init(&P.key);
	mbedtls_entropy_add_source(&P.entropy, entropy_src, NULL, 32, MBEDTLS_ENTROPY_SOURCE_STRONG);
	mbedtls_ctr_drbg_seed(&P.drbg, mbedtls_entropy_func, &P.entropy, NULL, 0);
	mbedtls_x509_crt_parse(&P.cert, (const unsigned char *)aa_hu_cert, strlen(aa_hu_cert) + 1);
	mbedtls_pk_parse_key(&P.key, (const unsigned char *)aa_hu_key, strlen(aa_hu_key) + 1, NULL, 0,
			     mbedtls_ctr_drbg_random, &P.drbg);
	mbedtls_ssl_config_defaults(&P.conf, MBEDTLS_SSL_IS_SERVER, MBEDTLS_SSL_TRANSPORT_STREAM,
				    MBEDTLS_SSL_PRESET_DEFAULT);
	mbedtls_ssl_conf_rng(&P.conf, mbedtls_ctr_drbg_random, &P.drbg);
	mbedtls_ssl_conf_authmode(&P.conf, MBEDTLS_SSL_VERIFY_NONE);
	mbedtls_ssl_conf_own_cert(&P.conf, &P.cert, &P.key);
	mbedtls_ssl_setup(&P.ssl, &P.conf);
	mbedtls_ssl_set_bio(&P.ssl, NULL, bio_send, bio_recv, NULL);
}

int main(int argc, char **argv)
{
	int port = 5277, i = 1, ch, done = 0, quit = 0;
	double until = 0;

	while (i < argc && argv[i][0] == '-') {
		if (!strcmp(argv[i], "-p") && i + 1 < argc)
			port = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-v"))
			P.verbose = 1;
		else if (!strcmp(argv[i], "-o") && i + 1 < argc)
			P.mic_path = argv[++i];
		else if (!strcmp(argv[i], "-V") && i + 1 < argc)
			video_load(argv[++i]);
		else if (!strcmp(argv[i], "-g") && i + 1 < argc)
			sscanf(argv[++i], "%d:%d:%d", &P.old_ms, &P.quiet_ms, &P.none_ms);
		else {
			fprintf(stderr,
				"usage: aa-phone [-v] [-p port] [-o mic.wav] [-V clip.264] [-g OLD:SILENT[:NONE]] step...\n"
				"-g: ms of the old track, of silence and of no data at all after a skip reports the new track\n"
				"steps (seconds of the head unit's clock): wait:S, media:S[:HZ], guide:S[:HZ], "
				"system:S[:HZ] (S 0: until stop:<name>), stop:media|guide|system, focus:N (1 gain, "
				"2 transient, 3 may duck, 4 release), voice:1|0, mic:S, "
				"nav:EVENT:METRES (4 right turn, 0 ends guidance), play, pause, next, prev, quit\n");
			return 2;
		}
		i++;
	}
	tls_init();
	P.fd = listen_on(port);
	for (;;) {
		struct pollfd pfd = { P.fd, POLLIN, 0 };
		uint8_t buf[16384];

		if (poll(&pfd, 1, 5) > 0) {
			ssize_t n = recv(P.fd, buf, sizeof(buf), 0);

			if (n <= 0) {
				say("head unit closed the connection");
				break;
			}
			q_put(&P.in, buf, (size_t)n);
			pump();
		}
		video_pump();
		if (!P.running || P.pings < 2)
			continue;
		for (ch = 0; ch < NCH; ch++)
			stream_pump(ch);
		if (P.st[CH_MEDIA].on && (int)track_pos() != P.told)
			send_status();
		if (P.mic_open && P.mic_close_at > 0 && gt() >= P.mic_close_at)
			mic(0);
		while (!done && gt() >= until) {
			if (i >= argc || (quit = step(argv[i++], &until))) {
				done = 1;
				break;
			}
		}
		if (done && (quit || !P.video.on) && !P.st[CH_MEDIA].on && !P.st[CH_SPEECH].on && !P.st[CH_SYSTEM].on && !P.mic_open)
			break;
	}
	mic_save();
	send_msg(CH_CONTROL, 0, 0x0f, "", 0);
	usleep(200000);
	close(P.fd);
	return 0;
}
