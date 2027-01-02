#include "aa.h"
#include "audio.h"
#include "focus.h"
#include "media.h"
#include "resample.h"
#include "ch5.h"
#include "wheel.h"
#include "rgi.h"
#include "gps.h"
#include "pb.h"

#include <stdarg.h>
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
	int driver_right, display_name, car_model, got_version, got_auth, got_discovery, got_open, got_setup, acks;
	int video_channel_seen;
	int rotary_key, dpad_keys;
	int nav_channel_seen, media_status_seen;
	unsigned sensors;
	unsigned events;
	int64_t lat, lon, speed, bearing, accuracy, altitude;
	uint64_t time_ms;
	int64_t night;
	int64_t low_fuel;
	int64_t gear;
	int64_t parking_brake;
	int audio_open, audio_setup, audio_acks, mic_open_resp, mic_bytes, focus_state[4], nfocus;
	int video_focus[8], nvideo_focus;
	uint64_t mic_ts;
	uint8_t rx[1 << 17];
	size_t rx_len;
} phone;

static struct aa_session *hu;
static size_t video_bytes;
static uint8_t video_last[64];
static size_t audio_bytes[AA_CH_MAX];
static int mic_event = -1, video_request = -1;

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

static char tls_suite[80];

static void log_cb(void *ctx, const char *msg)
{
	(void)ctx;
	if (!strncmp(msg, "tls established: ", 17))
		snprintf(tls_suite, sizeof(tls_suite), "%s", msg + 17);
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

static void audio_cb(void *ctx, int ch, const uint8_t *p, size_t n, uint64_t ts)
{
	(void)ctx;
	(void)p;
	(void)ts;
	if (ch >= 0 && ch < AA_CH_MAX)
		audio_bytes[ch] += n;
}

static void event_cb(void *ctx, const char *what, int value)
{
	(void)ctx;
	printf("  hu event %s %d\n", what, value);
	if (!strcmp(what, "mic"))
		mic_event = value;
	else if (!strcmp(what, "video_focus_request"))
		video_request = value;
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
		uint64_t side = 0;
		pbr r;
		pbf f;

		phone.got_discovery = 1;
		phone.driver_right = pb_find_uint(m, n, 6, &side) && side == AA_DRIVER_RIGHT;
		pbr_init(&r, m, n);
		while (pbr_next(&r, &f) > 0) {
			uint64_t cid;

			if (f.field == 14)
				phone.display_name = f.len == 11 && !memcmp(f.data, "MMI 3G test", 11);
			if (f.field == 17) {
				pbr hr;
				pbf hf;

				pbr_init(&hr, f.data, f.len);
				while (pbr_next(&hr, &hf) > 0)
					if (hf.field == 2)
						phone.car_model = hf.len == 4 && !memcmp(hf.data, "test", 4);
			}
			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == 3)
				phone.video_channel_seen = 1;
			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == AA_CH_INPUT) {
				pbr cr, kr;
				pbf cf, kf;

				pbr_init(&cr, f.data, f.len);
				while (pbr_next(&cr, &cf) > 0) {
					if (cf.field != 4)
						continue;
					pbr_init(&kr, cf.data, cf.len);
					while (pbr_next(&kr, &kf) > 0) {
						if (kf.field != 1)
							continue;
						phone.rotary_key |= kf.v == AA_KEY_ROTARY;
						phone.dpad_keys += kf.v >= AA_KEY_UP && kf.v <= AA_KEY_RIGHT;
					}
				}
			}
			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == AA_CH_NAVIGATION) {
				pbr nr;
				pbf nf;
				uint64_t type;

				pbr_init(&nr, f.data, f.len);
				while (pbr_next(&nr, &nf) > 0)
					if (nf.field == 8 && pb_find_uint(nf.data, nf.len, 2, &type))
						phone.nav_channel_seen = type == AA_CLUSTER_ENUM;
			}
			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == AA_CH_MEDIA_STATUS)
				phone.media_status_seen = 1;
			if (f.field == 1 && pb_find_uint(f.data, f.len, 1, &cid) && cid == 2) {
				pbr cr, sr;
				pbf cf, sf;

				pbr_init(&cr, f.data, f.len);
				while (pbr_next(&cr, &cf) > 0) {
					if (cf.field != 2)
						continue;
					pbr_init(&sr, cf.data, cf.len);
					while (pbr_next(&sr, &sf) > 0) {
						uint64_t t;

						if (sf.field == 1 && pb_find_uint(sf.data, sf.len, 1, &t) && t < 32)
							phone.sensors |= 1u << t;
					}
				}
			}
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
	} else if (ch == 3 && id == 0x8008) {
		uint64_t mode = 0;

		pb_find_uint(m, n, 1, &mode);
		if (phone.nvideo_focus < 8)
			phone.video_focus[phone.nvideo_focus++] = (int)mode;
	} else if (ch == 3 && id == 0x8004) {
		phone.acks++;
	} else if (ch == 4 && id == 8) {
		phone.audio_open = 1;
	} else if (ch == 4 && id == 0x8003) {
		phone.audio_setup = 1;
	} else if (ch == 4 && id == 0x8004) {
		phone.audio_acks++;
	} else if (ch == 7 && id == 0x8006) {
		phone.mic_open_resp = 1;
	} else if (ch == 7 && id == 0 && n >= 8) {
		int i;

		phone.mic_ts = 0;
		for (i = 0; i < 8; i++)
			phone.mic_ts = phone.mic_ts << 8 | m[i];
		phone.mic_bytes += (int)n - 8;
	} else if (ch == 0 && id == 0x13) {
		uint64_t st = 0;

		pb_find_uint(m, n, 1, &st);
		if (phone.nfocus < 4)
			phone.focus_state[phone.nfocus++] = (int)st;
	} else if (ch == 2 && id == 0x8003) {
		pbr r, lr;
		pbf f, lf;

		pbr_init(&r, m, n);
		while (pbr_next(&r, &f) > 0) {
			if (f.field >= 32)
				continue;
			phone.events |= 1u << f.field;
			if (f.field == AA_SENSOR_NIGHT)
				pb_find_uint(f.data, f.len, 1, (uint64_t *)&phone.night);
			if (f.field == AA_SENSOR_FUEL)
				pb_find_uint(f.data, f.len, 3, (uint64_t *)&phone.low_fuel);
			if (f.field == AA_SENSOR_GEAR)
				pb_find_uint(f.data, f.len, 1, (uint64_t *)&phone.gear);
			if (f.field == AA_SENSOR_PARKING_BRAKE)
				pb_find_uint(f.data, f.len, 1, (uint64_t *)&phone.parking_brake);
			if (f.field != AA_SENSOR_LOCATION)
				continue;
			pbr_init(&lr, f.data, f.len);
			while (pbr_next(&lr, &lf) > 0) {
				int64_t v = (int64_t)lf.v;

				switch (lf.field) {
				case 1: phone.time_ms = lf.v; break;
				case 2: phone.lat = (int32_t)v; break;
				case 3: phone.lon = (int32_t)v; break;
				case 4: phone.accuracy = v; break;
				case 5: phone.altitude = (int32_t)v; break;
				case 6: phone.speed = (int32_t)v; break;
				case 7: phone.bearing = (int32_t)v; break;
				}
			}
		}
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

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

static int ubx_rec(struct gps *g, int id, const uint8_t *payload, int n)
{
	uint8_t rec[128];

	memset(rec, 0, sizeof(rec));
	put32(rec, n + 8);
	rec[4] = GPS_REC_UBX;
	rec[16 + 2] = 0x01;
	rec[16 + 3] = id;
	rec[16 + 4] = n;
	memcpy(rec + 24, payload, n);
	return gps_record(g, rec, 24 + n);
}

static int gps_test(void)
{
	struct gps g;
	uint8_t sol[52], vel[36], utc[20], llh[28];
	uint32_t itow = 216000000;
	int rc;

	memset(&g, 0, sizeof(g));
	memset(sol, 0, sizeof(sol));
	memset(vel, 0, sizeof(vel));
	memset(utc, 0, sizeof(utc));
	memset(llh, 0, sizeof(llh));
	put32(llh, itow);
	put32(llh + 4, (uint32_t)246601234);
	put32(llh + 8, (uint32_t)594361234);
	put32(llh + 16, 41500);
	put32(llh + 20, 3200);
	if (ubx_rec(&g, 0x02, llh, 28) != 0)
		return 0;
	put32(sol, itow);
	sol[10] = 3;
	sol[11] = 0x0d;
	sol[47] = 9;
	put32(vel, itow);
	put32(vel + 20, 1389);
	put32(vel + 24, 27012345);
	put32(utc, itow);
	utc[12] = 2026 & 0xff;
	utc[13] = 2026 >> 8;
	utc[14] = 12;
	utc[15] = 12;
	utc[16] = 12;
	utc[17] = 30;
	utc[18] = 5;
	utc[19] = 7;
	ubx_rec(&g, 0x06, sol, 52);
	ubx_rec(&g, 0x12, vel, 36);
	ubx_rec(&g, 0x21, utc, 20);
	rc = ubx_rec(&g, 0x02, llh, 28);
	printf("gps: rc=%d lat=%d lon=%d acc=%u alt=%d speed=%d bearing=%d time=%llu sv=%d\n", rc, g.loc.lat_e7,
	       g.loc.lon_e7, g.loc.accuracy_mm, g.loc.altitude_cm, g.loc.speed_mms, g.loc.bearing_e6,
	       (unsigned long long)g.loc.time_ms, g.num_sv);
	return rc == 1 && g.loc.lat_e7 == 594361234 && g.loc.lon_e7 == 246601234 && g.loc.accuracy_mm == 3200 &&
	       g.loc.altitude_cm == 4150 && g.loc.speed_mms == 13890 && g.loc.bearing_e6 == 270123450 &&
	       g.loc.time_ms == 1797078605000ULL && g.num_sv == 9 && aa_set_location(hu, &g.loc) == 0;
}

static void pump(void)
{
	int i;

	for (i = 0; i < 100 && phone.in.off < phone.in.len; i++)
		p_pump();
}

static int audio_test(void)
{
	uint8_t b[64], pcm[1928], mic[640];
	pbw w;
	size_t i;

	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, 0);
	pbw_int(&w, 2, 3);
	p_send(4, 1, 7, w.buf, w.len, 0x4000);
	pump();
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, 0);
	p_send(4, 0, 0x8000, w.buf, w.len, 0x4000);
	pump();
	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, 9);
	pbw_uint(&w, 2, 0);
	p_send(4, 0, 0x8001, w.buf, w.len, 0x4000);
	for (i = 0; i < sizeof(pcm); i++)
		pcm[i] = (uint8_t)i;
	memset(pcm, 0, 8);
	p_send(4, 0, 0x0000, pcm, sizeof(pcm), 0x4000);
	p_send(4, 0, 0x0000, pcm, sizeof(pcm), 0x4000);
	pump();
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, 1);
	p_send(0, 0, 0x12, w.buf, w.len, 0x4000);
	pump();

	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, 0);
	pbw_int(&w, 2, 3);
	p_send(7, 1, 7, w.buf, w.len, 0x4000);
	pump();
	memset(mic, 0x11, sizeof(mic));
	aa_send_mic(hu, mic, sizeof(mic), 123);
	pbw_init(&w, b, sizeof(b));
	pbw_bool(&w, 1, 1);
	p_send(7, 0, 0x8005, w.buf, w.len, 0x4000);
	pump();
	aa_send_mic(hu, mic, sizeof(mic), 0x0102030405060708ULL);
	aa_audio_focus(hu, AA_FOCUS_LOSS);
	pump();
	printf("audio: open=%d setup=%d acks=%d bytes=%zu focus=%d,%d mic: event=%d resp=%d bytes=%d ts=0x%llx\n",
	       phone.audio_open, phone.audio_setup, phone.audio_acks, audio_bytes[AA_CH_MEDIA_AUDIO],
	       phone.focus_state[0], phone.focus_state[1], mic_event, phone.mic_open_resp, phone.mic_bytes,
	       (unsigned long long)phone.mic_ts);
	return phone.audio_open && phone.audio_setup && phone.audio_acks == 2 &&
	       audio_bytes[AA_CH_MEDIA_AUDIO] == 2 * (sizeof(pcm) - 8) && phone.nfocus == 2 &&
	       phone.focus_state[0] == AA_FOCUS_GAIN && phone.focus_state[1] == AA_FOCUS_LOSS && mic_event == 1 &&
	       phone.mic_open_resp && phone.mic_bytes == (int)sizeof(mic) && phone.mic_ts == 0x0102030405060708ULL;
}

static int ask_video(int mode)
{
	uint8_t b[16];
	pbw w;

	phone.nvideo_focus = 0;
	video_request = -1;
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 2, (unsigned)mode);
	p_send(3, 0, 0x8007, w.buf, w.len, 0x4000);
	pump();
	return video_request == mode;
}

static int video_focus_test(void)
{
	int ok = ask_video(AA_VIDEO_NATIVE) && phone.nvideo_focus == 0;

	aa_video_focus(hu, 0);
	pump();
	ok &= phone.nvideo_focus == 1 && phone.video_focus[0] == 2;
	ok &= ask_video(AA_VIDEO_NATIVE_TRANSIENT) && phone.nvideo_focus == 0;
	ok &= ask_video(1) && phone.nvideo_focus == 1 && phone.video_focus[0] == 1;
	printf("video focus: %s\n", ok ? "ok" : "FAILED");
	return ok;
}

static int video_hold_test(void)
{
	int ok = phone.nvideo_focus == 1 && phone.video_focus[0] == 2;

	ok &= ask_video(1) && phone.nvideo_focus == 1 && phone.video_focus[0] == 2;
	phone.nvideo_focus = 0;
	aa_video_release(hu);
	pump();
	ok &= phone.nvideo_focus == 1 && phone.video_focus[0] == 1;
	aa_video_release(hu);
	pump();
	ok &= phone.nvideo_focus == 1;
	printf("video hold: %s\n", ok ? "ok" : "FAILED");
	return ok;
}

static char hmi_lines[64][24];
static int n_hmi;

static void t_hmi(const char *line)
{
	if (n_hmi < 64)
		snprintf(hmi_lines[n_hmi++], sizeof(hmi_lines[0]), "%.*s", (int)strcspn(line, "\n"), line);
}

static void t_log(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	printf("  focus: ");
	vprintf(fmt, ap);
	printf("\n");
	va_end(ap);
}

static int saw(const char *line)
{
	int i;

	for (i = 0; i < n_hmi; i++)
		if (!strcmp(hmi_lines[i], line))
			return 1;
	return 0;
}

static int resample_test(void)
{
	static int16_t in[4800 * 2], out[4410 * 2 + 8];
	struct resample r;
	size_t i, n = 0, k;
	int ok = 1;

	for (i = 0; i < 4800; i++) {
		in[2 * i] = (int16_t)(i * 6);
		in[2 * i + 1] = (int16_t)-(int)(i * 6);
	}
	resample_init(&r, 48000, 44100, 2);
	for (k = 0; k < 4800; k += 480)
		n += resample_run(&r, in + 2 * k, 480, out + 2 * n);
	for (i = 1; i + 1 < n; i++) {
		double want = (double)i * 48000 / 44100 - 1;
		int d = out[2 * i] - (int)(want * 6);

		if (d < -2 || d > 2 || out[2 * i + 1] + out[2 * i] < -1 || out[2 * i + 1] + out[2 * i] > 1)
			ok = 0;
	}
	ok &= n >= 4409 && n <= 4411;
	resample_init(&r, 11025, 16000, 1);
	n = resample_run(&r, in, 1103, out);
	ok &= n >= 1600 && n <= 1602;
	printf("resample: %zu frames, %s\n", n, ok ? "ok" : "FAILED");
	return ok;
}

static char media_lines[16][200];
static int n_media;

static void m_line(void *ctx, const char *line)
{
	(void)ctx;
	if (n_media < 16)
		snprintf(media_lines[n_media++], sizeof(media_lines[0]), "%s", line);
}

static int media_test(void)
{
	uint8_t b[512], sb[256], lb[128], mb[128];
	char path[64];
	pbw w, src, list, song;
	int ok, action, start, i;

	pbw_init(&src, sb, sizeof(sb));
	pbw_str(&src, 1, "/spotify");
	pbw_str(&src, 2, "Spotify");
	pbw_init(&w, b, sizeof(b));
	pbw_str(&w, 1, "/");
	pbw_msg(&w, 2, &src);
	media_decode(AA_CH_MEDIA_BROWSER, 0x8001, w.buf, w.len, m_line, NULL);

	pbw_init(&list, lb, sizeof(lb));
	pbw_str(&list, 1, "/spotify/liked");
	pbw_uint(&list, 2, 1);
	pbw_str(&list, 3, "Liked\tSongs");
	pbw_init(&song, mb, sizeof(mb));
	pbw_str(&song, 1, "/spotify/liked/1");
	pbw_str(&song, 2, "Song");
	pbw_str(&song, 3, "Artist");
	pbw_init(&w, b, sizeof(b));
	pbw_msg(&w, 1, &list);
	pbw_int(&w, 2, 0);
	pbw_int(&w, 3, 25);
	pbw_msg(&w, 4, &song);
	media_decode(AA_CH_MEDIA_BROWSER, 0x8003, w.buf, w.len, m_line, NULL);

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, 2);
	pbw_str(&w, 2, "Spotify");
	pbw_uint(&w, 3, 42);
	media_decode(AA_CH_MEDIA_STATUS, 0x8001, w.buf, w.len, m_line, NULL);
	pbw_init(&w, b, sizeof(b));
	pbw_str(&w, 1, "Song");
	pbw_str(&w, 2, "Artist");
	pbw_uint(&w, 6, 200);
	media_decode(AA_CH_MEDIA_STATUS, 0x8003, w.buf, w.len, m_line, NULL);
	for (i = 0; i < n_media; i++)
		printf("  media: %s\n", media_lines[i]);
	ok = n_media == 8 && !strcmp(media_lines[0], "AAB ROOT 0 -1\t/\t") &&
	     !strcmp(media_lines[1], "AAB I S\t/spotify\tSpotify") && !strcmp(media_lines[2], "AAB END") &&
	     !strcmp(media_lines[3], "AAB LIST 0 25\t/spotify/liked\tLiked Songs") &&
	     !strcmp(media_lines[4], "AAB I M\t/spotify/liked/1\tSong\tArtist\t") && !strcmp(media_lines[5], "AAB END") &&
	     !strcmp(media_lines[6], "AAM STATE 2 42 0 0 0\tSpotify") &&
	     !strcmp(media_lines[7], "AAM META 200\tSong\tArtist\t\t");
	ok &= media_parse_request("B G 20 /spotify/liked", &action, &start, path, sizeof(path)) == 'G' && start == 20 &&
	      !strcmp(path, "/spotify/liked");
	ok &= media_parse_request("B I 5 /a b", &action, &start, path, sizeof(path)) == 'I' && action == 5 &&
	      !strcmp(path, "/a b");
	printf("media: %s\n", ok ? "ok" : "FAILED");
	return ok;
}

static int focus_test(void)
{
	struct focus_io io = { t_hmi, t_log };
	int conn[FOCUS_SLOTS] = { 29, -1, 0, 113, 112 };
	struct audio_cfg c;
	int ok = 1;

	audio_defaults(&c);
	ok &= audio_cfg_line(&c, "media.conn 29") == 1 && audio_cfg_line(&c, "speech.dev 0,5") == 1 &&
	      audio_cfg_line(&c, "mic.chan 1") == 1 && audio_cfg_line(&c, "media.gain 150") == 1 &&
	      audio_cfg_line(&c, "bogus.key 1") < 0 && audio_cfg_line(&c, "# comment x") == 0;
	ok &= c.out[AUDIO_MEDIA].conn == 29 && !strcmp(c.out[AUDIO_SPEECH].dev, "0,5") && c.mic_chan == 1 &&
	      c.gain[AUDIO_MEDIA] == 150 && c.out[AUDIO_MEDIA].rate == 44100 && c.out[AUDIO_MEDIA].src_rate == 48000 &&
	      c.out[AUDIO_SPEECH].vconn == 117 && c.mic_voices == 8 && audio_stream_of(5) == AUDIO_SPEECH;

	focus_init(conn, &io);
	focus_hmi(1);
	ok &= saw("AM N 0");
	focus_am("AM NAV 116");
	focus_session(1);
	focus_active(FOCUS_MEDIA, 1);
	ok &= saw("AM R 29") && focus_state(FOCUS_MEDIA) == 1;
	focus_am("AM START 29");
	ok &= saw("AM F 29") && focus_state(FOCUS_MEDIA) == 2;
	focus_am("AM FADED 29");
	focus_active(FOCUS_SPEECH, 1);
	ok &= saw("AM R 116");
	focus_am("AM START 116");
	focus_am("AM PAUSE 29");
	ok &= saw("AM F 116") && saw("AM D 29") && focus_state(FOCUS_MEDIA) == 4;
	focus_active(FOCUS_SPEECH, 0);
	focus_am("AM STOP 116");
	focus_am("AM START 29");
	ok &= saw("AM X 116") && saw("AM D 116") && focus_state(FOCUS_MEDIA) == 2;
	focus_active(FOCUS_MIC, 1);
	focus_active(FOCUS_VOICE, 1);
	ok &= saw("AM R 113") && saw("AM R 112");
	focus_am("AM START 113");
	focus_am("AM START 112");
	ok &= saw("AM F 113") && saw("AM F 112");
	focus_active(FOCUS_VOICE, 0);
	focus_active(FOCUS_MIC, 0);
	ok &= saw("AM X 112") && saw("AM X 113");
	n_hmi = 0;
	focus_session(0);
	ok &= saw("AM X 29") && !saw("AM R 12") && focus_state(FOCUS_MEDIA) == 0;
	n_hmi = 0;
	focus_session(1);
	focus_active(FOCUS_MEDIA, 1);
	focus_am("AM START 29");
	focus_am("AM STOP 29");
	ok &= saw("AM D 29") && focus_state(FOCUS_MEDIA) == 0;
	n_hmi = 0;
	focus_session(0);
	ok &= !saw("AM X 29") && n_hmi == 0;
	printf("focus: %s\n", ok ? "ok" : "FAILED");
	return ok;
}

static int ch5_test(void)
{
	static const uint8_t single[] = { 12, 0, 1, 0, 1, 0x34, 0x12 };
	static const uint8_t list[] = { 0, 2, 16, 0, 8, 0, 1, 0, 0x5a, 0x01, 0x00, 12, 0, 1, 0, 0, 0x02, 0x00 };
	static const uint8_t back[] = { 3, 1, 4, 0, 2, 0, 0, 0, 0x34, 0x12 };
	static const uint8_t ahead[] = { 3, 1, 4, 0, 1, 0, 0, 0, 0x34, 0x12 };
	struct ch5 c;
	int a, b;

	memset(&c, 0, sizeof(c));
	if (ch5_record(&c, ahead, sizeof(ahead)) != (CH5_REVERSE | CH5_RAW) || c.reverse ||
	    ch5_record(&c, back, sizeof(back)) != (CH5_REVERSE | CH5_RAW) || !c.reverse ||
	    ch5_record(&c, back, sizeof(back)) != 0 ||
	    ch5_record(&c, ahead, sizeof(ahead)) != (CH5_REVERSE | CH5_RAW) || c.reverse)
		return 0;

	memset(&c, 0, sizeof(c));
	a = ch5_record(&c, single, sizeof(single));
	if (a != (CH5_REVERSE | CH5_RAW) || !c.reverse)
		return 0;
	b = ch5_record(&c, list, sizeof(list));
	printf("ch5: single=%d list=%d reverse=%d temp=0x%02x\n", a, b, c.reverse, c.outside_temp_raw);
	return b == (CH5_REVERSE | CH5_OUTSIDE_TEMP | CH5_RAW) && !c.reverse && c.outside_temp_raw == 0x5a &&
	       ch5_record(&c, list, 3) == -1 && aa_set_gear(hu, AA_GEAR_REVERSE) == 0;
}

static int wheel_test(void)
{
	static const uint8_t rec[] = { 2, 1, 8, 0, 0x0b, 0xf0, 0, 0, 0, 0, 0, 0, 0x84, 0xee };
	struct wheel w;
	struct ch5 c;
	uint16_t n[4] = { 65000, 0, 0, 0 }, ts = 65000;
	int i, v, moved = -1, stopped = -1;

	memset(&c, 0, sizeof(c));
	if (!(ch5_record(&c, rec, sizeof(rec)) & CH5_WHEEL) || c.wheel[0] != 0xf00b || c.wheel_mask != 1 ||
	    c.wheel_ts != 0xee84)
		return 0;
	memset(&w, 0, sizeof(w));
	for (i = 0; i < 30; i++, ts += 100)
		wheel_add(&w, 1, n, ts);
	if (w.rolling || wheel_speed(&w) != -1)
		return 0;
	for (i = 0; i < 300; i++, ts += 100) {
		n[0] += 67;
		wheel_add(&w, 1, n, ts);
		if (w.rolling && moved < 0)
			moved = i;
		if (i % 30 == 29)
			wheel_calibrate(&w, 13870);
	}
	v = wheel_speed(&w);
	for (i = 0; i < 30; i++, ts += 100) {
		wheel_add(&w, 1, n, ts);
		if (!w.rolling && stopped < 0)
			stopped = i;
	}
	printf("wheel: %d um, %d mm/s, rolling after %d, standing after %d\n", w.um, v, moved, stopped);
	return w.um > 20600 && w.um < 20800 && v > 13800 && v < 13940 && moved == 0 && stopped == 19 &&
	       wheel_speed(&w) == 0;
}

static struct aa_nav navs[8];
static int nnav;

static void nav_cb(void *ctx, const struct aa_nav *nav)
{
	(void)ctx;
	if (nnav < 8)
		navs[nnav++] = *nav;
}

static void nav_send(int id, const pbw *w)
{
	p_send(AA_CH_NAVIGATION, 0, id, w->buf, w->len, 0x4000);
	pump();
}

static int nav_test(void)
{
	uint8_t b[128], b1[64], b2[64], b3[32];
	pbw w, s1, s2, s3;
	int ok;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, AA_NAV_ACTIVE);
	nav_send(0x8003, &w);

	pbw_init(&w, b, sizeof(b));
	pbw_str(&w, 1, "T\xc3\xb5nism\xc3\xa4gi");
	pbw_uint(&w, 2, 2);
	pbw_uint(&w, 3, 4);
	nav_send(0x8004, &w);

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, 420);
	pbw_uint(&w, 2, 30);
	nav_send(0x8005, &w);

	pbw_init(&s2, b2, sizeof(b2));
	pbw_uint(&s2, 1, AA_MAN_ROUNDABOUT_CCW_ANGLE);
	pbw_uint(&s2, 2, 3);
	pbw_uint(&s2, 3, 270);
	pbw_init(&s3, b3, sizeof(b3));
	pbw_str(&s3, 1, "Main");
	pbw_init(&s1, b1, sizeof(b1));
	pbw_msg(&s1, 1, &s2);
	pbw_msg(&s1, 2, &s3);
	pbw_init(&w, b, sizeof(b));
	pbw_msg(&w, 1, &s1);
	nav_send(0x8006, &w);

	pbw_init(&w, b, sizeof(b));
	pbw_init(&s2, b2, sizeof(b2));
	pbw_uint(&s2, 1, 250);
	pbw_init(&s1, b1, sizeof(b1));
	pbw_msg(&s1, 1, &s2);
	pbw_uint(&s1, 2, 20);
	pbw_msg(&w, 1, &s1);
	pbw_init(&s2, b2, sizeof(b2));
	pbw_uint(&s2, 1, 12000);
	pbw_init(&s1, b1, sizeof(b1));
	pbw_msg(&s1, 1, &s2);
	pbw_str(&s1, 2, "12:30");
	pbw_uint(&s1, 3, 900);
	pbw_msg(&w, 2, &s1);
	pbw_init(&s3, b3, sizeof(b3));
	pbw_str(&s3, 1, "Cur");
	pbw_msg(&w, 3, &s3);
	nav_send(0x8007, &w);

	ok = nnav == 5 && navs[0].has == AA_NAV_STATUS && navs[0].status == AA_NAV_ACTIVE &&
	     navs[1].has == AA_NAV_TURN && navs[1].maneuver == AA_MAN_RIGHT && !strcmp(navs[1].road, "T\xc3\xb5nism\xc3\xa4gi") &&
	     navs[2].has == AA_NAV_DIST && navs[2].dist_m == 420 && navs[2].dist_s == 30 &&
	     navs[3].has == AA_NAV_TURN && navs[3].maneuver == AA_MAN_ROUNDABOUT_CCW_ANGLE && navs[3].exit == 3 &&
	     navs[3].angle == 270 && !strcmp(navs[3].road, "Main") &&
	     navs[4].has == (AA_NAV_DIST | AA_NAV_DEST | AA_NAV_ROAD) && navs[4].dist_m == 250 && navs[4].dist_s == 20 &&
	     navs[4].dest_m == 12000 && navs[4].dest_s == 900 && !strcmp(navs[4].cur_road, "Cur") &&
	     aa_nav_legacy(13, 2) == AA_MAN_ROUNDABOUT_CCW_ANGLE && aa_nav_legacy(19, 3) == AA_MAN_DESTINATION;
	printf("nav: %d updates, desc %d, media desc %d, %s\n", nnav, phone.nav_channel_seen, phone.media_status_seen,
	       ok ? "ok" : "FAILED");
	return ok && phone.nav_channel_seen && phone.media_status_seen;
}

static int rgi_at(int maneuver, int exit, int angle, int dist, int *rht, const char *want)
{
	uint8_t b[RGI_MAX];
	char got[160];
	int i, n = rgi_maneuver(maneuver, exit, angle, dist, rht, b), len = 0;

	for (i = 0; i < n; i++)
		len += snprintf(got + len, sizeof(got) - len, i ? ",%02x" : "%02x", b[i]);
	if (strcmp(got, want))
		printf("rgi: maneuver %d exit %d angle %d: %s, want %s\n", maneuver, exit, angle, got, want);
	return !strcmp(got, want);
}

static int rgi_is(int maneuver, int exit, int angle, int *rht, const char *want)
{
	return rgi_at(maneuver, exit, angle, 0, rht, want);
}

static int road_is(int maneuver, int exit, int angle, const char *road, const char *want)
{
	char got[120];

	rgi_road(maneuver, exit, angle, road, got, sizeof(got));
	if (strcmp(got, want))
		printf("rgi: road '%s', want '%s'\n", got, want);
	return !strcmp(got, want);
}

static int rgi_test(void)
{
	uint8_t b[RGI_MAX];
	int rht = 1, ok;

	ok = rgi_is(AA_MAN_RIGHT, 0, 0, &rht, "0d,c0") && rgi_is(AA_MAN_SLIGHT_LEFT, 0, 0, &rht, "0d,20") &&
	     rgi_is(AA_MAN_SHARP_RIGHT, 0, 0, &rht, "0d,a0") && rgi_is(AA_MAN_STRAIGHT, 0, 0, &rht, "0d,00") &&
	     rgi_is(AA_MAN_U_TURN_LEFT, 0, 0, &rht, "19,40") && rgi_is(AA_MAN_FORK_RIGHT, 0, 0, &rht, "13,c0,ff") &&
	     rgi_is(AA_MAN_OFF_RAMP_RIGHT, 0, 0, &rht, "0f,c0,c0") && rgi_is(AA_MAN_MERGE_LEFT, 0, 0, &rht, "0c,40") &&
	     rgi_is(AA_MAN_DESTINATION_LEFT, 0, 0, &rht, "03") && rgi_is(AA_MAN_UNKNOWN, 0, 0, &rht, "0b,ff") &&
	     rgi_is(AA_MAN_ROUNDABOUT_ENTER, 0, 0, &rht, "1d,00") &&
	     rgi_is(AA_MAN_ROUNDABOUT_CCW_ANGLE, 3, 270, &rht, "15,40,80,c0,00") &&
	     rgi_is(AA_MAN_ROUNDABOUT_CCW, 2, 0, &rht, "15,00,80,c0") && rht == 1 &&
	     rgi_is(AA_MAN_ROUNDABOUT_CW_ANGLE, 3, 270, &rht, "16,c0,80,00,40") && rht == 0 &&
	     rgi_is(AA_MAN_ROUNDABOUT_EXIT, 1, 0, &rht, "0d,20") && rgi_recalc(b) == 2 && b[0] == 10 && b[1] == 0 &&
	     rgi_roundabout_dir(25) == 0xc0 && rgi_roundabout_dir(50) == 0x00 && rgi_roundabout_dir(75) == 0x40 &&
	     rgi_roundabout_dir(100) == 0x80 &&
	     rgi_at(AA_MAN_DESTINATION, 0, 0, -1, &rht, "04,00") &&
	     rgi_at(AA_MAN_DESTINATION_RIGHT, 0, 0, RGI_ARRIVED_METERS + 1, &rht, "04,00") &&
	     rgi_at(AA_MAN_DESTINATION, 0, 0, RGI_ARRIVED_METERS, &rht, "03") &&
	     rgi_is_destination(AA_MAN_DESTINATION_LEFT) && !rgi_is_destination(AA_MAN_UNKNOWN) &&
	     rgi_is(AA_MAN_ROUNDABOUT_ENTER_CW, 0, 0, &rht, "1d,00") && rht == 0 &&
	     rgi_is(AA_MAN_ROUNDABOUT_EXIT_CCW, 2, 0, &rht, "0d,e0") && rht == 1 &&
	     rgi_is(AA_MAN_ROUNDABOUT_EXIT, 0, 0, &rht, "0d,e0") &&
	     rgi_is(AA_MAN_ROUNDABOUT_EXIT_CW, 0, 0, &rht, "0d,20") && rht == 0 &&
	     rgi_is(AA_MAN_ROUNDABOUT_CCW_ANGLE, 2, 270, &rht, "15,40,80,e0") &&
	     rgi_is(AA_MAN_ROUNDABOUT_CCW_ANGLE, 3, 360, &rht, "15,80,80,d0,30") &&
	     rgi_is(AA_MAN_ROUNDABOUT_ENTER_CCW, 0, 0, &rht, "1d,00") && rht == 1 &&
	     rgi_is(AA_MAN_FERRY_BOAT_LEFT, 0, 0, &rht, "0d,40") && rgi_is(AA_MAN_FERRY_BOAT_RIGHT, 0, 0, &rht, "0d,c0") &&
	     rgi_is(AA_MAN_FERRY_TRAIN_LEFT, 0, 0, &rht, "0d,40") && rgi_is(AA_MAN_FERRY_TRAIN_RIGHT, 0, 0, &rht, "0d,c0") &&
	     road_is(AA_MAN_ROUNDABOUT_ENTER_CCW, 2, 0, "Main", "Main") &&
	     road_is(AA_MAN_ROUNDABOUT_CCW, 2, 0, "Main", "Exit 2: Main") &&
	     road_is(AA_MAN_ROUNDABOUT_CW, 3, 0, "", "Exit 3") &&
	     road_is(AA_MAN_ROUNDABOUT_CCW_ANGLE, 2, 170, "Main", "Main") &&
	     road_is(AA_MAN_ROUNDABOUT_CCW, 0, 0, "Main", "Main") && road_is(AA_MAN_RIGHT, 2, 0, "Main", "Main");
	printf("rgi: %s\n", ok ? "ok" : "FAILED");
	return ok;
}

static void sensor_start(int type)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, type);
	pbw_int(&w, 2, 0);
	p_send(2, 0, 0x8001, w.buf, w.len, 0x4000);
}

int main(int argc, char **argv)
{
	struct aa_config cfg = { "MMI 3G", "test", 2, 140, 0, 0,
				 AA_FEAT_MEDIA_AUDIO | AA_FEAT_MIC | AA_FEAT_NAV_STATUS | AA_FEAT_MEDIA_STATUS, 800, 480, 1,
				 1u << AA_SENSOR_LOCATION | 1u << AA_SENSOR_FUEL | 1u << AA_SENSOR_GEAR |
				 1u << AA_SENSOR_PARKING_BRAKE };
	struct aa_io io;
	int rc, hold_ok, gps_ok, audio_ok, focus_ok, nav_ok, i;
	unsigned want_sensors = 1u << AA_SENSOR_LOCATION | 1u << AA_SENSOR_NIGHT | 1u << AA_SENSOR_DRIVING_STATUS |
				1u << AA_SENSOR_FUEL | 1u << AA_SENSOR_GEAR | 1u << AA_SENSOR_PARKING_BRAKE;

	cfg.tls_chacha = argc > 1 ? atoi(argv[1]) : 0;
	cfg.hold_video = argc > 2 && !strcmp(argv[2], "hold");
	cfg.rotary_only = argc > 2 && !strcmp(argv[2], "rotary");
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
	io.audio = audio_cb;
	io.event = event_cb;
	io.nav = nav_cb;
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

	hold_ok = !cfg.hold_video || video_hold_test();
	aa_set_night(hu, 1);
	sensor_start(AA_SENSOR_NIGHT);
	sensor_start(AA_SENSOR_LOCATION);
	sensor_start(AA_SENSOR_FUEL);
	sensor_start(AA_SENSOR_GEAR);
	sensor_start(AA_SENSOR_PARKING_BRAKE);
	gps_ok = gps_test() && aa_set_low_fuel(hu, 1) == 0 && ch5_test() && wheel_test() && aa_set_parking_brake(hu, 1) == 0;
	for (i = 0; i < 100 && phone.in.off < phone.in.len; i++)
		p_pump();
	printf("sensors=0x%x events=0x%x night=%lld location %lld,%lld acc=%lld alt=%lld speed=%lld bearing=%lld "
	       "time=%llu\n",
	       phone.sensors, phone.events, (long long)phone.night, (long long)phone.lat, (long long)phone.lon,
	       (long long)phone.accuracy, (long long)phone.altitude, (long long)phone.speed, (long long)phone.bearing,
	       (unsigned long long)phone.time_ms);

	nav_ok = nav_test() && rgi_test();
	audio_ok = audio_test() && video_focus_test();
	focus_ok = focus_test() && resample_test() && media_test();
	rc = hold_ok && audio_ok && focus_ok && nav_ok && phone.got_version && phone.got_auth && phone.got_discovery && phone.driver_right && phone.display_name &&
	     phone.car_model && phone.video_channel_seen && phone.rotary_key && phone.dpad_keys == (cfg.rotary_only ? 0 : 4) &&
	     phone.got_open && phone.got_setup && phone.acks == 1 && video_bytes == 40000 && video_last[3] == 1 &&
	     mbedtls_ssl_get_peer_cert(&phone.ssl) != NULL && gps_ok && phone.sensors == want_sensors &&
	     phone.events == (1u << AA_SENSOR_NIGHT | 1u << AA_SENSOR_LOCATION | 1u << AA_SENSOR_FUEL |
			      1u << AA_SENSOR_GEAR | 1u << AA_SENSOR_PARKING_BRAKE) &&
	     phone.night == 1 && phone.low_fuel == 1 && phone.gear == AA_GEAR_REVERSE && phone.parking_brake == 1 &&
	     phone.lat == 594361234 && phone.lon == 246601234 && phone.accuracy == 3200 && phone.altitude == 4150 &&
	     phone.speed == 13890 && phone.bearing == 270123450 && phone.time_ms == 1797078605000ULL;
	printf("version=%d auth=%d discovery=%d video_desc=%d open=%d setup=%d acks=%d video_bytes=%zu "
	       "client_cert=%d\n",
	       phone.got_version, phone.got_auth, phone.got_discovery, phone.video_channel_seen, phone.got_open,
	       phone.got_setup, phone.acks, video_bytes, mbedtls_ssl_get_peer_cert(&phone.ssl) != NULL);
	if (!!strstr(tls_suite, "CHACHA20") != !!cfg.tls_chacha)
		rc = 0;
	printf("tls %s\n", tls_suite);
	printf("%s\n", rc ? "PASS" : "FAIL");
	aa_free(hu);
	return rc ? 0 : 1;
}
