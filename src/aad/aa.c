#include "aa.h"
#include "pb.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/error.h"
#include "mbedtls/pk.h"
#include "mbedtls/ssl.h"
#include "mbedtls/x509_crt.h"

#define FRAME_FIRST 0x01
#define FRAME_LAST 0x02
#define FRAME_CONTROL 0x04
#define FRAME_ENCRYPTED 0x08
#define MAX_FRAME_PAYLOAD 0x4000
#define TLS_SUITES 96

enum {
	MSG_VERSION_REQUEST = 0x0001,
	MSG_VERSION_RESPONSE = 0x0002,
	MSG_SSL_HANDSHAKE = 0x0003,
	MSG_AUTH_COMPLETE = 0x0004,
	MSG_SERVICE_DISCOVERY_REQUEST = 0x0005,
	MSG_SERVICE_DISCOVERY_RESPONSE = 0x0006,
	MSG_CHANNEL_OPEN_REQUEST = 0x0007,
	MSG_CHANNEL_OPEN_RESPONSE = 0x0008,
	MSG_PING_REQUEST = 0x000b,
	MSG_PING_RESPONSE = 0x000c,
	MSG_NAVIGATION_FOCUS_REQUEST = 0x000d,
	MSG_NAVIGATION_FOCUS_RESPONSE = 0x000e,
	MSG_SHUTDOWN_REQUEST = 0x000f,
	MSG_SHUTDOWN_RESPONSE = 0x0010,
	MSG_VOICE_SESSION_REQUEST = 0x0011,
	MSG_AUDIO_FOCUS_REQUEST = 0x0012,
	MSG_AUDIO_FOCUS_RESPONSE = 0x0013,

	MSG_AV_MEDIA_WITH_TIMESTAMP = 0x0000,
	MSG_AV_MEDIA = 0x0001,
	MSG_AV_SETUP_REQUEST = 0x8000,
	MSG_AV_START = 0x8001,
	MSG_AV_STOP = 0x8002,
	MSG_AV_SETUP_RESPONSE = 0x8003,
	MSG_AV_MEDIA_ACK = 0x8004,
	MSG_AV_INPUT_OPEN_REQUEST = 0x8005,
	MSG_AV_INPUT_OPEN_RESPONSE = 0x8006,
	MSG_VIDEO_FOCUS_REQUEST = 0x8007,
	MSG_VIDEO_FOCUS_INDICATION = 0x8008,

	MSG_INPUT_EVENT = 0x8001,
	MSG_INPUT_BINDING_REQUEST = 0x8002,
	MSG_INPUT_BINDING_RESPONSE = 0x8003,

	MSG_SENSOR_START_REQUEST = 0x8001,
	MSG_SENSOR_START_RESPONSE = 0x8002,
	MSG_SENSOR_EVENT = 0x8003,

	MSG_NAV_STATUS = 0x8003,
	MSG_NAV_TURN = 0x8004,
	MSG_NAV_TURN_DISTANCE = 0x8005,
	MSG_NAV_STATE = 0x8006,
	MSG_NAV_POSITION = 0x8007,

	MSG_MEDIA_STATUS = 0x8001,
	MSG_MEDIA_METADATA = 0x8003,
};

enum { ST_IDLE, ST_VERSION, ST_HANDSHAKE, ST_RUNNING, ST_STOPPED };

struct buf {
	uint8_t *p;
	size_t len;
	size_t cap;
	size_t off;
};

struct chan {
	struct buf rx;
	int open;
	int session;
	int started;
	uint32_t total;
};

struct aa_session {
	unsigned video_unacked;
	struct aa_config cfg;
	struct aa_io io;
	int state;
	struct buf stream;
	struct buf tls_in;
	struct buf tls_out;
	struct chan ch[AA_CH_MAX];
	uint8_t *scratch;
	size_t scratch_cap;
	uint64_t last_ping;
	int night;
	int driving;
	struct aa_location loc;
	int speed_mms;
	int rpm;
	int headlight;
	int low_fuel;
	int gear;
	int parking_brake;
	unsigned have;
	unsigned started;
	int media_state;

	mbedtls_ssl_context ssl;
	mbedtls_ssl_config conf;
	int suites[TLS_SUITES];
	mbedtls_ctr_drbg_context drbg;
	mbedtls_entropy_context entropy;
	mbedtls_x509_crt cert;
	mbedtls_pk_context key;
};

static void aalog(struct aa_session *s, const char *fmt, ...)
{
	char msg[256];
	va_list ap;

	if (!s->io.log)
		return;
	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	s->io.log(s->io.ctx, msg);
}

static void tls_err(struct aa_session *s, const char *what, int rc)
{
	char e[128];

	mbedtls_strerror(rc, e, sizeof(e));
	aalog(s, "%s: -0x%04x %s", what, -rc, e);
}

static int buf_reserve(struct buf *b, size_t extra)
{
	if (b->off && b->off == b->len) {
		b->off = 0;
		b->len = 0;
	}
	if (b->len + extra > b->cap) {
		size_t cap = b->cap ? b->cap : 4096;
		uint8_t *p;

		if (b->off) {
			memmove(b->p, b->p + b->off, b->len - b->off);
			b->len -= b->off;
			b->off = 0;
		}
		while (b->len + extra > cap)
			cap *= 2;
		if (cap != b->cap) {
			p = realloc(b->p, cap);
			if (!p)
				return -1;
			b->p = p;
			b->cap = cap;
		}
	}
	return 0;
}

static int buf_append(struct buf *b, const void *p, size_t n)
{
	if (buf_reserve(b, n) < 0)
		return -1;
	memcpy(b->p + b->len, p, n);
	b->len += n;
	return 0;
}

static void buf_free(struct buf *b)
{
	free(b->p);
	memset(b, 0, sizeof(*b));
}

static int bio_send(void *ctx, const unsigned char *p, size_t n)
{
	struct aa_session *s = ctx;

	if (buf_append(&s->tls_out, p, n) < 0)
		return MBEDTLS_ERR_SSL_ALLOC_FAILED;
	return (int)n;
}

static int bio_recv(void *ctx, unsigned char *p, size_t n)
{
	struct aa_session *s = ctx;
	size_t avail = s->tls_in.len - s->tls_in.off;

	if (!avail)
		return MBEDTLS_ERR_SSL_WANT_READ;
	if (n > avail)
		n = avail;
	memcpy(p, s->tls_in.p + s->tls_in.off, n);
	s->tls_in.off += n;
	return (int)n;
}

static int entropy_cb(void *ctx, unsigned char *out, size_t len, size_t *olen)
{
	struct aa_session *s = ctx;

	if (!s->io.entropy || s->io.entropy(s->io.ctx, out, len) < 0)
		return MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
	*olen = len;
	return 0;
}

static uint8_t *scratch(struct aa_session *s, size_t n)
{
	if (n > s->scratch_cap) {
		uint8_t *p = realloc(s->scratch, n);

		if (!p)
			return NULL;
		s->scratch = p;
		s->scratch_cap = n;
	}
	return s->scratch;
}

static int send_frame(struct aa_session *s, int ch, int flags, const uint8_t *payload, size_t n, size_t total)
{
	uint8_t hdr[8];
	size_t hl;
	uint8_t *f;
	int rc;

	hdr[0] = ch;
	hdr[1] = flags;
	hdr[2] = n >> 8;
	hdr[3] = n;
	hl = 4;
	if ((flags & (FRAME_FIRST | FRAME_LAST)) == FRAME_FIRST) {
		hdr[4] = total >> 24;
		hdr[5] = total >> 16;
		hdr[6] = total >> 8;
		hdr[7] = total;
		hl = 8;
	}
	f = malloc(hl + n);
	if (!f)
		return -1;
	memcpy(f, hdr, hl);
	memcpy(f + hl, payload, n);
	rc = s->io.send(s->io.ctx, f, hl + n);
	free(f);
	return rc < 0 ? -1 : 0;
}

static int encrypt(struct aa_session *s, const uint8_t *p, size_t n)
{
	size_t done = 0;
	int rc;

	s->tls_out.len = 0;
	s->tls_out.off = 0;
	while (done < n) {
		rc = mbedtls_ssl_write(&s->ssl, p + done, n - done);
		if (rc < 0) {
			tls_err(s, "ssl_write", rc);
			return -1;
		}
		done += rc;
	}
	return 0;
}

static int send_msg(struct aa_session *s, int ch, int control, int encrypted, int id, const uint8_t *payload,
		    size_t n)
{
	size_t total = n + 2, off = 0;
	uint8_t *msg = scratch(s, total);

	if (!msg)
		return -1;
	msg[0] = id >> 8;
	msg[1] = id;
	if (n)
		memcpy(msg + 2, payload, n);

	while (off < total) {
		size_t chunk = total - off > MAX_FRAME_PAYLOAD ? MAX_FRAME_PAYLOAD : total - off;
		int flags = (off == 0 ? FRAME_FIRST : 0) | (off + chunk == total ? FRAME_LAST : 0);
		int rc;

		if (control)
			flags |= FRAME_CONTROL;
		if (encrypted) {
			flags |= FRAME_ENCRYPTED;
			if (encrypt(s, msg + off, chunk) < 0)
				return -1;
			rc = send_frame(s, ch, flags, s->tls_out.p, s->tls_out.len, total);
		} else {
			rc = send_frame(s, ch, flags, msg + off, chunk, total);
		}
		if (rc < 0)
			return -1;
		off += chunk;
	}
	return 0;
}

static int send_pb(struct aa_session *s, int ch, int id, const pbw *w)
{
	if (w->err)
		return -1;
	return send_msg(s, ch, 0, 1, id, w->buf, w->len);
}

static int send_status(struct aa_session *s, int ch, int control, int id, int status)
{
	uint8_t b[8];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, status);
	return send_msg(s, ch, control, 1, id, w.buf, w.len);
}

static int handshake_step(struct aa_session *s)
{
	int rc;

	s->tls_out.len = 0;
	s->tls_out.off = 0;
	rc = mbedtls_ssl_handshake(&s->ssl);
	if (s->tls_out.len) {
		if (send_msg(s, AA_CH_CONTROL, 0, 0, MSG_SSL_HANDSHAKE, s->tls_out.p, s->tls_out.len) < 0)
			return -1;
	}
	if (rc == MBEDTLS_ERR_SSL_WANT_READ || rc == MBEDTLS_ERR_SSL_WANT_WRITE)
		return 0;
	if (rc != 0) {
		tls_err(s, "handshake", rc);
		return -1;
	}
	aalog(s, "tls established: %s", mbedtls_ssl_get_ciphersuite(&s->ssl));
	s->state = ST_RUNNING;
	{
		uint8_t b[2] = { 0x08, 0x00 };

		return send_msg(s, AA_CH_CONTROL, 0, 0, MSG_AUTH_COMPLETE, b, 2);
	}
}

static void audio_channel(pbw *ch, int type, int rate, int channels)
{
	uint8_t cb[32];
	pbw cfg;

	pbw_uint(ch, 1, 1);
	pbw_uint(ch, 2, type);
	pbw_init(&cfg, cb, sizeof(cb));
	pbw_uint(&cfg, 1, rate);
	pbw_uint(&cfg, 2, 16);
	pbw_uint(&cfg, 3, channels);
	pbw_msg(ch, 3, &cfg);
}

static int send_service_discovery(struct aa_session *s)
{
	static const int keys[] = {
		AA_KEY_ROTARY, AA_KEY_ENTER, AA_KEY_BACK, AA_KEY_HOME, AA_KEY_UP, AA_KEY_DOWN, AA_KEY_LEFT,
		AA_KEY_RIGHT, AA_KEY_PHONE, AA_KEY_CALL_END, AA_KEY_TOGGLE_PLAY, AA_KEY_NEXT, AA_KEY_PREV,
		AA_KEY_PLAY, AA_KEY_PAUSE,
		AA_KEY_MIC, AA_KEY_MENU, AA_KEY_MEDIA, AA_KEY_NAV, AA_KEY_RADIO, AA_KEY_TEL,
	};
	unsigned sensors = s->cfg.sensors | 1u << AA_SENSOR_DRIVING_STATUS | 1u << AA_SENSOR_NIGHT;
	uint8_t out[2048], db[256], cb[256], sb[64];
	char display[96];
	pbw w, desc, ch, sub;
	unsigned i;

	pbw_init(&w, out, sizeof(out));

	pbw_init(&desc, db, sizeof(db));
	pbw_uint(&desc, 1, AA_CH_SENSOR);
	pbw_init(&ch, cb, sizeof(cb));
	for (i = 0; i < 32; i++) {
		if (!(sensors & 1u << i))
			continue;
		pbw_init(&sub, sb, sizeof(sb));
		pbw_uint(&sub, 1, i);
		pbw_msg(&ch, 1, &sub);
	}
	pbw_msg(&desc, 2, &ch);
	pbw_msg(&w, 1, &desc);

	pbw_init(&desc, db, sizeof(db));
	pbw_uint(&desc, 1, AA_CH_VIDEO);
	pbw_init(&ch, cb, sizeof(cb));
	pbw_uint(&ch, 1, 3);
	pbw_init(&sub, sb, sizeof(sb));
	pbw_uint(&sub, 1, 1);
	pbw_uint(&sub, 2, s->cfg.video_fps_code);
	pbw_uint(&sub, 3, s->cfg.margin_w);
	pbw_uint(&sub, 4, s->cfg.margin_h);
	pbw_uint(&sub, 5, s->cfg.dpi);
	pbw_msg(&ch, 4, &sub);
	pbw_bool(&ch, 5, 1);
	pbw_msg(&desc, 3, &ch);
	pbw_msg(&w, 1, &desc);

	pbw_init(&desc, db, sizeof(db));
	pbw_uint(&desc, 1, AA_CH_INPUT);
	pbw_init(&ch, cb, sizeof(cb));
	for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
		if (s->cfg.rotary_only && keys[i] >= AA_KEY_UP && keys[i] <= AA_KEY_RIGHT)
			continue;
		pbw_uint(&ch, 1, keys[i]);
	}
	if (s->cfg.features & AA_FEAT_TOUCH) {
		pbw_init(&sub, sb, sizeof(sb));
		pbw_uint(&sub, 1, s->cfg.touch_w);
		pbw_uint(&sub, 2, s->cfg.touch_h);
		pbw_msg(&ch, 2, &sub);
	}
	pbw_msg(&desc, 4, &ch);
	pbw_msg(&w, 1, &desc);

	if (s->cfg.features & AA_FEAT_MEDIA_AUDIO) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_MEDIA_AUDIO);
		pbw_init(&ch, cb, sizeof(cb));
		audio_channel(&ch, 3, 48000, 2);
		pbw_msg(&desc, 3, &ch);
		pbw_msg(&w, 1, &desc);
	}
	if (s->cfg.features & AA_FEAT_SPEECH_AUDIO) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_SPEECH_AUDIO);
		pbw_init(&ch, cb, sizeof(cb));
		audio_channel(&ch, 1, 16000, 1);
		pbw_msg(&desc, 3, &ch);
		pbw_msg(&w, 1, &desc);
	}
	if (s->cfg.features & AA_FEAT_SYSTEM_AUDIO) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_SYSTEM_AUDIO);
		pbw_init(&ch, cb, sizeof(cb));
		audio_channel(&ch, 2, 16000, 1);
		pbw_msg(&desc, 3, &ch);
		pbw_msg(&w, 1, &desc);
	}

	if (s->cfg.features & AA_FEAT_MIC) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_AV_INPUT);
		pbw_init(&ch, cb, sizeof(cb));
		pbw_uint(&ch, 1, 1);
		pbw_init(&sub, sb, sizeof(sb));
		pbw_uint(&sub, 1, 16000);
		pbw_uint(&sub, 2, 16);
		pbw_uint(&sub, 3, 1);
		pbw_msg(&ch, 2, &sub);
		pbw_msg(&desc, 5, &ch);
		pbw_msg(&w, 1, &desc);
	}

	if (s->cfg.features & AA_FEAT_NAV_STATUS) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_NAVIGATION);
		pbw_init(&ch, cb, sizeof(cb));
		pbw_uint(&ch, 1, 500);
		pbw_uint(&ch, 2, AA_CLUSTER_ENUM);
		pbw_msg(&desc, 8, &ch);
		pbw_msg(&w, 1, &desc);
	}
	if (s->cfg.features & AA_FEAT_MEDIA_STATUS) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_MEDIA_STATUS);
		pbw_init(&ch, cb, sizeof(cb));
		pbw_msg(&desc, 9, &ch);
		pbw_msg(&w, 1, &desc);
	}
	if (s->cfg.features & AA_FEAT_MEDIA_BROWSER) {
		pbw_init(&desc, db, sizeof(db));
		pbw_uint(&desc, 1, AA_CH_MEDIA_BROWSER);
		pbw_init(&ch, cb, sizeof(cb));
		pbw_msg(&desc, 11, &ch);
		pbw_msg(&w, 1, &desc);
	}

	pbw_str(&w, 2, s->cfg.name);
	pbw_str(&w, 3, s->cfg.model);
	pbw_str(&w, 4, "2009");
	pbw_str(&w, 5, "0001");
	pbw_uint(&w, 6, s->cfg.right_hand_drive ? AA_DRIVER_RIGHT : AA_DRIVER_LEFT);
	pbw_str(&w, 7, "mmi3g-aa");
	pbw_str(&w, 8, "MMI 3G High");
	pbw_str(&w, 9, "1");
	pbw_str(&w, 10, "0.1");
	pbw_uint(&w, 13, 0);
	snprintf(display, sizeof(display), "%s %s", s->cfg.name, s->cfg.model);
	pbw_str(&w, 14, display);
	pbw_init(&sub, cb, sizeof(cb));
	pbw_str(&sub, 1, s->cfg.name);
	pbw_str(&sub, 2, s->cfg.model);
	pbw_str(&sub, 3, "2009");
	pbw_str(&sub, 4, "0001");
	pbw_str(&sub, 5, "mmi3g-aa");
	pbw_str(&sub, 6, "MMI 3G High");
	pbw_str(&sub, 7, "1");
	pbw_str(&sub, 8, "0.1");
	pbw_msg(&w, 17, &sub);
	return send_pb(s, AA_CH_CONTROL, MSG_SERVICE_DISCOVERY_RESPONSE, &w);
}

static int send_ping(struct aa_session *s)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, (int64_t)s->io.now_us(s->io.ctx));
	return send_pb(s, AA_CH_CONTROL, MSG_PING_REQUEST, &w);
}

static int send_sensor(struct aa_session *s, int type)
{
	uint8_t b[96], sb[80];
	pbw w, sub;

	if (type < 0 || type >= 32 || !(s->have & 1u << type))
		return 0;
	pbw_init(&w, b, sizeof(b));
	pbw_init(&sub, sb, sizeof(sb));
	switch (type) {
	case AA_SENSOR_DRIVING_STATUS:
		pbw_int(&sub, 1, s->driving ? 31 : 0);
		break;
	case AA_SENSOR_NIGHT:
		pbw_bool(&sub, 1, s->night);
		break;
	case AA_SENSOR_LOCATION:
		pbw_uint(&sub, 1, s->loc.time_ms);
		pbw_int(&sub, 2, s->loc.lat_e7);
		pbw_int(&sub, 3, s->loc.lon_e7);
		if (s->loc.has & AA_LOC_ACCURACY)
			pbw_uint(&sub, 4, s->loc.accuracy_mm);
		if (s->loc.has & AA_LOC_ALTITUDE)
			pbw_int(&sub, 5, s->loc.altitude_cm);
		if (s->loc.has & AA_LOC_SPEED)
			pbw_int(&sub, 6, s->loc.speed_mms);
		if (s->loc.has & AA_LOC_BEARING)
			pbw_int(&sub, 7, s->loc.bearing_e6);
		break;
	case AA_SENSOR_SPEED:
		pbw_int(&sub, 1, s->speed_mms);
		break;
	case AA_SENSOR_RPM:
		pbw_int(&sub, 1, s->rpm);
		break;
	case AA_SENSOR_LIGHT:
		pbw_uint(&sub, 1, s->headlight);
		break;
	case AA_SENSOR_FUEL:
		pbw_bool(&sub, 3, s->low_fuel);
		break;
	case AA_SENSOR_GEAR:
		pbw_uint(&sub, 1, s->gear);
		break;
	case AA_SENSOR_PARKING_BRAKE:
		pbw_bool(&sub, 1, s->parking_brake);
		break;
	default:
		return 0;
	}
	pbw_msg(&w, type, &sub);
	return send_pb(s, AA_CH_SENSOR, MSG_SENSOR_EVENT, &w);
}

static int sensor_update(struct aa_session *s, int type)
{
	s->have |= 1u << type;
	if (s->state == ST_RUNNING && s->started & 1u << type)
		return send_sensor(s, type);
	return 0;
}

static int handle_control(struct aa_session *s, int id, const uint8_t *p, size_t n)
{
	uint64_t v = 0;
	uint8_t b[32];
	pbw w;
	int deny;

	switch (id) {
	case MSG_VERSION_RESPONSE:
		if (n >= 6)
			aalog(s, "version response %u.%u status %u", p[0] << 8 | p[1], p[2] << 8 | p[3],
			     p[4] << 8 | p[5]);
		s->state = ST_HANDSHAKE;
		return handshake_step(s);
	case MSG_SSL_HANDSHAKE:
		if (s->state != ST_HANDSHAKE)
			return 0;
		if (buf_append(&s->tls_in, p, n) < 0)
			return -1;
		return handshake_step(s);
	case MSG_SERVICE_DISCOVERY_REQUEST:
		aalog(s, "service discovery request");
		if (s->io.event)
			s->io.event(s->io.ctx, "discovery", 0);
		return send_service_discovery(s);
	case MSG_PING_REQUEST:
		pb_find_uint(p, n, 1, &v);
		pbw_init(&w, b, sizeof(b));
		pbw_int(&w, 1, (int64_t)v);
		return send_pb(s, AA_CH_CONTROL, MSG_PING_RESPONSE, &w);
	case MSG_PING_RESPONSE:
		return 0;
	case MSG_AUDIO_FOCUS_REQUEST:
		pb_find_uint(p, n, 1, &v);
		aalog(s, "audio focus request %u", (unsigned)v);
		if (s->io.event)
			s->io.event(s->io.ctx, "audio_focus", (int)v);
		pbw_init(&w, b, sizeof(b));
		if (v == 1 && s->io.media_focus && (deny = s->io.media_focus(s->io.ctx)))
			pbw_uint(&w, 1, deny);
		else
			pbw_uint(&w, 1, v == 4 ? 3 : v == 2 ? 2 : v == 3 ? 7 : 1);
		return send_pb(s, AA_CH_CONTROL, MSG_AUDIO_FOCUS_RESPONSE, &w);
	case MSG_NAVIGATION_FOCUS_REQUEST:
		pbw_init(&w, b, sizeof(b));
		pbw_uint(&w, 1, 2);
		return send_pb(s, AA_CH_CONTROL, MSG_NAVIGATION_FOCUS_RESPONSE, &w);
	case MSG_SHUTDOWN_REQUEST:
		aalog(s, "shutdown request");
		send_pb(s, AA_CH_CONTROL, MSG_SHUTDOWN_RESPONSE, (pbw_init(&w, b, sizeof(b)), &w));
		s->state = ST_STOPPED;
		return 0;
	case MSG_VOICE_SESSION_REQUEST:
		pb_find_uint(p, n, 1, &v);
		if (s->io.event)
			s->io.event(s->io.ctx, "voice_session", (int)v);
		return 0;
	}
	aalog(s, "control: unhandled message 0x%04x (%u bytes)", id, (unsigned)n);
	return 0;
}

static int av_ack(struct aa_session *s, int ch)
{
	uint8_t b[16];
	pbw w;

	pbw_init(&w, b, sizeof(b));
	pbw_int(&w, 1, s->ch[ch].session);
	pbw_uint(&w, 2, 1);
	return send_pb(s, ch, MSG_AV_MEDIA_ACK, &w);
}

int aa_audio_focus(struct aa_session *s, int state)
{
	uint8_t b[8];
	pbw w;

	if (s->state != ST_RUNNING)
		return 0;
	aalog(s, "audio focus state %d", state);
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, state);
	return send_pb(s, AA_CH_CONTROL, MSG_AUDIO_FOCUS_RESPONSE, &w);
}

int aa_media_get(struct aa_session *s, const char *path, int start)
{
	uint8_t b[600];
	pbw w;

	if (s->state != ST_RUNNING || !s->ch[AA_CH_MEDIA_BROWSER].open)
		return -1;
	pbw_init(&w, b, sizeof(b));
	pbw_str(&w, 1, path);
	pbw_int(&w, 2, start);
	pbw_bool(&w, 3, 0);
	aalog(s, "media get '%s' from %d", path, start);
	return send_pb(s, AA_CH_MEDIA_BROWSER, 0x8005, &w);
}

int aa_media_input(struct aa_session *s, int action, const char *path)
{
	uint8_t b[600], ib[8];
	pbw w, in;

	if (s->state != ST_RUNNING || !s->ch[AA_CH_MEDIA_BROWSER].open)
		return -1;
	pbw_init(&in, ib, sizeof(ib));
	pbw_uint(&in, 1, action);
	pbw_init(&w, b, sizeof(b));
	pbw_msg(&w, 1, &in);
	pbw_str(&w, 2, path);
	aalog(s, "media input %d on '%s'", action, path);
	return send_pb(s, AA_CH_MEDIA_BROWSER, 0x8006, &w);
}

int aa_send_mic(struct aa_session *s, const uint8_t *pcm, size_t n, uint64_t ts)
{
	uint8_t *m;
	uint32_t hi, lo;
	int i, rc;

	if (s->state != ST_RUNNING || !s->ch[AA_CH_AV_INPUT].started)
		return 0;
	m = malloc(n + 8);
	if (!m)
		return -1;
	hi = (uint32_t)(ts >> 32);
	lo = (uint32_t)ts;
	for (i = 0; i < 4; i++) {
		m[i] = (uint8_t)(hi >> (24 - 8 * i));
		m[4 + i] = (uint8_t)(lo >> (24 - 8 * i));
	}
	memcpy(m + 8, pcm, n);
	rc = send_msg(s, AA_CH_AV_INPUT, 0, 1, MSG_AV_MEDIA_WITH_TIMESTAMP, m, n + 8);
	free(m);
	return rc;
}

int aa_video_ack(struct aa_session *s)
{
	if (!s->video_unacked)
		return 0;
	s->video_unacked--;
	return av_ack(s, AA_CH_VIDEO);
}

unsigned aa_video_unacked(const struct aa_session *s)
{
	return s->video_unacked;
}

int aa_video_focus(struct aa_session *s, int focused)
{
	uint8_t b[8];
	pbw w;

	if (s->state != ST_RUNNING || !s->ch[AA_CH_VIDEO].open)
		return 0;
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, focused && !s->cfg.hold_video ? 1 : 2);
	pbw_bool(&w, 2, 0);
	return send_pb(s, AA_CH_VIDEO, MSG_VIDEO_FOCUS_INDICATION, &w);
}

int aa_video_release(struct aa_session *s)
{
	if (!s->cfg.hold_video)
		return 0;
	s->cfg.hold_video = 0;
	return aa_video_focus(s, 1);
}

static int handle_av(struct aa_session *s, int ch, int id, const uint8_t *p, size_t n)
{
	uint64_t v = 0;
	uint8_t b[16];
	pbw w;

	switch (id) {
	case MSG_AV_SETUP_REQUEST:
		pbw_init(&w, b, sizeof(b));
		pbw_uint(&w, 1, 2);
		pbw_uint(&w, 2, 1);
		pbw_uint(&w, 3, 0);
		if (send_pb(s, ch, MSG_AV_SETUP_RESPONSE, &w) < 0)
			return -1;
		if (ch == AA_CH_VIDEO)
			return aa_video_focus(s, 1);
		return 0;
	case MSG_AV_START:
		pb_find_uint(p, n, 1, &v);
		s->ch[ch].session = (int)v;
		s->ch[ch].started = 1;
		aalog(s, "channel %d start session %d", ch, (int)v);
		if (s->io.event)
			s->io.event(s->io.ctx, ch == AA_CH_VIDEO ? "video_start" : "audio_start", ch);
		return 0;
	case MSG_AV_STOP:
		s->ch[ch].started = 0;
		aalog(s, "channel %d stop", ch);
		if (s->io.event)
			s->io.event(s->io.ctx, ch == AA_CH_VIDEO ? "video_stop" : "audio_stop", ch);
		return 0;
	case MSG_AV_MEDIA_WITH_TIMESTAMP:
	case MSG_AV_MEDIA: {
		uint64_t ts = 0;

		if (id == MSG_AV_MEDIA_WITH_TIMESTAMP) {
			int i;

			if (n < 8)
				return 0;
			for (i = 0; i < 8; i++)
				ts = ts << 8 | p[i];
			p += 8;
			n -= 8;
		}
		if (ch == AA_CH_VIDEO) {
			if (s->io.video)
				s->io.video(s->io.ctx, p, n, ts);
			if (s->io.defer_video_ack) {
				s->video_unacked++;
				return 0;
			}
		} else if (s->io.audio) {
			s->io.audio(s->io.ctx, ch, p, n, ts);
		}
		return av_ack(s, ch);
	}
	case MSG_VIDEO_FOCUS_REQUEST:
		pb_find_uint(p, n, 2, &v);
		aalog(s, "video focus request mode %u", (unsigned)v);
		if (s->io.event)
			s->io.event(s->io.ctx, "video_focus_request", (int)v);
		if (v == AA_VIDEO_NATIVE || v == AA_VIDEO_NATIVE_TRANSIENT)
			return 0;
		return aa_video_focus(s, 1);
	case MSG_AV_INPUT_OPEN_REQUEST:
		pb_find_uint(p, n, 1, &v);
		s->ch[ch].started = v != 0;
		aalog(s, "channel %d input %s", ch, v ? "open" : "close");
		pbw_init(&w, b, sizeof(b));
		pbw_uint(&w, 1, 0);
		pbw_int(&w, 2, s->ch[ch].session);
		if (send_pb(s, ch, MSG_AV_INPUT_OPEN_RESPONSE, &w) < 0)
			return -1;
		if (s->io.event)
			s->io.event(s->io.ctx, "mic", v != 0);
		return 0;
	case MSG_AV_MEDIA_ACK:
		return 0;
	}
	aalog(s, "av channel %d: unhandled message 0x%04x (%u bytes)", ch, id, (unsigned)n);
	return 0;
}

static void pb_str(const pbf *f, char *dst, size_t cap)
{
	size_t n = f->len < cap - 1 ? f->len : cap - 1;

	if (n < f->len)
		while (n > 0 && (f->data[n] & 0xc0) == 0x80)
			n--;
	memcpy(dst, f->data, n);
	dst[n] = 0;
}

static const pbf *pb_sub(const uint8_t *p, size_t n, int field, pbf *f)
{
	pbr r;

	pbr_init(&r, p, n);
	while (pbr_next(&r, f) > 0)
		if (f->field == field && f->type == PB_LEN)
			return f;
	return NULL;
}

static int pb_sub_uint(const uint8_t *p, size_t n, int sub, int field, uint64_t *v)
{
	pbf f;

	if (!pb_sub(p, n, sub, &f))
		return 0;
	return pb_find_uint(f.data, f.len, field, v);
}

int aa_nav_legacy(int event, int side)
{
	int right = side == 2;

	switch (event) {
	case 1: return AA_MAN_DEPART;
	case 2: return AA_MAN_NAME_CHANGE;
	case 3: return right ? AA_MAN_SLIGHT_RIGHT : AA_MAN_SLIGHT_LEFT;
	case 4: return right ? AA_MAN_RIGHT : AA_MAN_LEFT;
	case 5: return right ? AA_MAN_SHARP_RIGHT : AA_MAN_SHARP_LEFT;
	case 6: return right ? AA_MAN_U_TURN_RIGHT : AA_MAN_U_TURN_LEFT;
	case 7: return right ? AA_MAN_ON_RAMP_RIGHT : AA_MAN_ON_RAMP_LEFT;
	case 8: return right ? AA_MAN_OFF_RAMP_RIGHT : AA_MAN_OFF_RAMP_LEFT;
	case 9: return right ? AA_MAN_FORK_RIGHT : AA_MAN_FORK_LEFT;
	case 10: return side == 1 ? AA_MAN_MERGE_LEFT : right ? AA_MAN_MERGE_RIGHT : AA_MAN_MERGE;
	case 11: return AA_MAN_ROUNDABOUT_ENTER;
	case 12: return AA_MAN_ROUNDABOUT_EXIT;
	case 13: return AA_MAN_ROUNDABOUT_CCW_ANGLE;
	case 14: return AA_MAN_STRAIGHT;
	case 16: return AA_MAN_FERRY_BOAT;
	case 17: return AA_MAN_FERRY_TRAIN;
	case 19: return side == 1 ? AA_MAN_DESTINATION_LEFT : right ? AA_MAN_DESTINATION_RIGHT : AA_MAN_DESTINATION;
	}
	return AA_MAN_UNKNOWN;
}

static void log_nav_state(struct aa_session *s, const uint8_t *p, size_t n)
{
	char hex[3 * 64 + 1];
	size_t i, j;

	for (i = 0; i < n && i < 1024; i += 64) {
		for (j = 0; j < 64 && i + j < n; j++)
			sprintf(hex + 3 * j, " %02x", p[i + j]);
		aalog(s, "nav state %u/%u:%s", (unsigned)i, (unsigned)n, hex);
	}
}

static int handle_nav(struct aa_session *s, int id, const uint8_t *p, size_t n)
{
	struct aa_nav nav;
	uint64_t v = 0, side = 3;
	pbf f, g;

	memset(&nav, 0, sizeof(nav));
	switch (id) {
	case MSG_NAV_STATUS:
		pb_find_uint(p, n, 1, &v);
		nav.has = AA_NAV_STATUS;
		nav.status = (int)v;
		aalog(s, "nav status %d", nav.status);
		break;
	case MSG_NAV_TURN:
		nav.has = AA_NAV_TURN;
		if (pb_sub(p, n, 1, &f))
			pb_str(&f, nav.road, sizeof(nav.road));
		pb_find_uint(p, n, 2, &side);
		pb_find_uint(p, n, 3, &v);
		nav.maneuver = aa_nav_legacy((int)v, (int)side);
		v = 0;
		pb_find_uint(p, n, 5, &v);
		nav.exit = (int)v;
		v = 0;
		pb_find_uint(p, n, 6, &v);
		nav.angle = (int)v;
		break;
	case MSG_NAV_TURN_DISTANCE:
		nav.has = AA_NAV_DIST;
		pb_find_uint(p, n, 1, &v);
		nav.dist_m = (int)v;
		v = 0;
		pb_find_uint(p, n, 2, &v);
		nav.dist_s = (int)v;
		break;
	case MSG_NAV_STATE:
		log_nav_state(s, p, n);
		if (!pb_sub(p, n, 1, &f))
			return 0;
		nav.has = AA_NAV_TURN;
		if (pb_sub(f.data, f.len, 1, &g)) {
			pb_find_uint(g.data, g.len, 1, &v);
			nav.maneuver = (int)v;
			v = 0;
			pb_find_uint(g.data, g.len, 2, &v);
			nav.exit = (int)v;
			v = 0;
			pb_find_uint(g.data, g.len, 3, &v);
			nav.angle = (int)v;
		}
		if (pb_sub(f.data, f.len, 2, &g) && pb_sub(g.data, g.len, 1, &g))
			pb_str(&g, nav.road, sizeof(nav.road));
		break;
	case MSG_NAV_POSITION: {
		char hex[3 * 48 + 1];
		size_t i;

		for (i = 0; i < n && i < 48; i++)
			sprintf(hex + 3 * i, " %02x", p[i]);
		hex[3 * i] = 0;
		aalog(s, "nav position (%u bytes):%s", (unsigned)n, hex);
	}
		if (pb_sub(p, n, 1, &f)) {
			nav.has |= AA_NAV_DIST;
			pb_sub_uint(f.data, f.len, 1, 1, &v);
			nav.dist_m = (int)v;
			v = 0;
			pb_find_uint(f.data, f.len, 2, &v);
			nav.dist_s = (int)v;
		}
		if (pb_sub(p, n, 2, &f)) {
			nav.has |= AA_NAV_DEST;
			v = 0;
			pb_sub_uint(f.data, f.len, 1, 1, &v);
			nav.dest_m = (int)v;
			v = 0;
			pb_find_uint(f.data, f.len, 3, &v);
			nav.dest_s = (int)v;
		}
		if (pb_sub(p, n, 3, &f)) {
			nav.has |= AA_NAV_ROAD;
			if (pb_sub(f.data, f.len, 1, &g))
				pb_str(&g, nav.cur_road, sizeof(nav.cur_road));
		}
		break;
	default:
		aalog(s, "nav: message 0x%04x (%u bytes)", id, (unsigned)n);
		return 0;
	}
	if (nav.has & AA_NAV_TURN)
		aalog(s, "nav turn 0x%04x maneuver %d exit %d angle %d road '%s'", id, nav.maneuver, nav.exit,
		      nav.angle, nav.road);
	if (nav.has && s->io.nav)
		s->io.nav(s->io.ctx, &nav);
	return 0;
}

static int handle_media_status(struct aa_session *s, int id, const uint8_t *p, size_t n)
{
	char song[96] = "", artist[96] = "", album[96] = "";
	uint64_t v = 0;
	pbf f;
	pbr r;

	if (id == MSG_MEDIA_STATUS) {
		pb_find_uint(p, n, 1, &v);
		if ((int)v != s->media_state) {
			s->media_state = (int)v;
			aalog(s, "media state %d", (int)v);
		}
		return 0;
	}
	if (id != MSG_MEDIA_METADATA)
		return 0;
	pbr_init(&r, p, n);
	while (pbr_next(&r, &f) > 0) {
		if (f.type != PB_LEN)
			continue;
		if (f.field == 1)
			pb_str(&f, song, sizeof(song));
		else if (f.field == 2)
			pb_str(&f, artist, sizeof(artist));
		else if (f.field == 3)
			pb_str(&f, album, sizeof(album));
	}
	pb_find_uint(p, n, 6, &v);
	aalog(s, "media '%s' by '%s' on '%s', %u s", song, artist, album, (unsigned)v);
	return 0;
}

static int handle_message(struct aa_session *s, int ch, int flags, const uint8_t *p, size_t n)
{
	int id;
	uint64_t v = 0;

	if (n < 2)
		return 0;
	id = p[0] << 8 | p[1];
	p += 2;
	n -= 2;

	if (ch == AA_CH_CONTROL)
		return handle_control(s, id, p, n);

	if ((flags & FRAME_CONTROL) && id == MSG_CHANNEL_OPEN_REQUEST) {
		aalog(s, "channel %d open", ch);
		s->ch[ch].open = 1;
		return send_status(s, ch, 1, MSG_CHANNEL_OPEN_RESPONSE, 0);
	}

	switch (ch) {
	case AA_CH_INPUT:
		if (id == MSG_INPUT_BINDING_REQUEST)
			return send_status(s, ch, 0, MSG_INPUT_BINDING_RESPONSE, 0);
		break;
	case AA_CH_SENSOR:
		if (id == MSG_SENSOR_START_REQUEST) {
			pb_find_uint(p, n, 1, &v);
			aalog(s, "sensor start %u", (unsigned)v);
			if (send_status(s, ch, 0, MSG_SENSOR_START_RESPONSE, 0) < 0)
				return -1;
			if (v >= 32)
				return 0;
			s->started |= 1u << v;
			return send_sensor(s, (int)v);
		}
		break;
	case AA_CH_NAVIGATION:
		return handle_nav(s, id, p, n);
	case AA_CH_MEDIA_STATUS:
		if (s->io.media)
			s->io.media(s->io.ctx, ch, id, p, n);
		return handle_media_status(s, id, p, n);
	case AA_CH_MEDIA_BROWSER:
		aalog(s, "media browser message 0x%04x (%u bytes)", id, (unsigned)n);
		if (s->io.media)
			s->io.media(s->io.ctx, ch, id, p, n);
		return 0;
	case AA_CH_VIDEO:
	case AA_CH_MEDIA_AUDIO:
	case AA_CH_SPEECH_AUDIO:
	case AA_CH_SYSTEM_AUDIO:
	case AA_CH_AV_INPUT:
		return handle_av(s, ch, id, p, n);
	}
	aalog(s, "channel %d: unhandled message 0x%04x (%u bytes)", ch, id, (unsigned)n);
	return 0;
}

static int decrypt_into(struct aa_session *s, struct buf *dst, const uint8_t *p, size_t n)
{
	uint8_t tmp[4096];
	int rc;

	if (buf_append(&s->tls_in, p, n) < 0)
		return -1;
	for (;;) {
		rc = mbedtls_ssl_read(&s->ssl, tmp, sizeof(tmp));
		if (rc > 0) {
			if (buf_append(dst, tmp, rc) < 0)
				return -1;
			continue;
		}
		if (rc == MBEDTLS_ERR_SSL_WANT_READ || rc == 0)
			return 0;
		tls_err(s, "ssl_read", rc);
		return -1;
	}
}

static int handle_frame(struct aa_session *s, int ch, int flags, const uint8_t *p, size_t n)
{
	struct chan *c;
	int rc;

	if (ch >= AA_CH_MAX) {
		aalog(s, "frame for unknown channel %d", ch);
		return 0;
	}
	c = &s->ch[ch];
	if (flags & FRAME_FIRST)
		c->rx.len = 0;
	if (flags & FRAME_ENCRYPTED) {
		if (decrypt_into(s, &c->rx, p, n) < 0)
			return -1;
	} else if (buf_append(&c->rx, p, n) < 0) {
		return -1;
	}
	if (!(flags & FRAME_LAST))
		return 0;
	rc = handle_message(s, ch, flags, c->rx.p, c->rx.len);
	c->rx.len = 0;
	return rc;
}

int aa_feed(struct aa_session *s, const uint8_t *data, size_t len)
{
	struct buf *b = &s->stream;

	if (buf_append(b, data, len) < 0)
		return -1;
	for (;;) {
		const uint8_t *p = b->p + b->off;
		size_t avail = b->len - b->off, hl, fl;
		int flags;

		if (avail < 4)
			break;
		flags = p[1];
		hl = (flags & (FRAME_FIRST | FRAME_LAST)) == FRAME_FIRST ? 8 : 4;
		if (avail < hl)
			break;
		fl = (size_t)p[2] << 8 | p[3];
		if (avail < hl + fl)
			break;
		b->off += hl + fl;
		if (handle_frame(s, p[0], flags, p + hl, fl) < 0)
			return -1;
		if (s->state == ST_STOPPED)
			break;
	}
	if (b->off == b->len) {
		b->off = 0;
		b->len = 0;
	}
	return 0;
}

int aa_tick(struct aa_session *s)
{
	uint64_t now;

	if (s->state != ST_RUNNING)
		return 0;
	now = s->io.now_us(s->io.ctx);
	if (now - s->last_ping > 1000000) {
		s->last_ping = now;
		return send_ping(s);
	}
	return 0;
}

uint64_t aa_next_tick_us(const struct aa_session *s)
{
	if (!s || s->state != ST_RUNNING)
		return 0;
	return s->last_ping ? s->last_ping + 1000001ULL : 1;
}

int aa_running(const struct aa_session *s)
{
	return s->state != ST_STOPPED;
}

int aa_established(const struct aa_session *s)
{
	return s->state == ST_RUNNING;
}

static int send_input(struct aa_session *s, const pbw *events, int field)
{
	uint8_t b[64];
	pbw w;

	if (s->state != ST_RUNNING || !s->ch[AA_CH_INPUT].open)
		return 0;
	pbw_init(&w, b, sizeof(b));
	pbw_uint(&w, 1, s->io.now_us(s->io.ctx));
	pbw_msg(&w, field, events);
	return send_pb(s, AA_CH_INPUT, MSG_INPUT_EVENT, &w);
}

int aa_send_key(struct aa_session *s, int code, int pressed)
{
	uint8_t eb[16], lb[24];
	pbw e, l;

	pbw_init(&e, eb, sizeof(eb));
	pbw_uint(&e, 1, code);
	pbw_bool(&e, 2, pressed);
	pbw_uint(&e, 3, 0);
	pbw_bool(&e, 4, 0);
	pbw_init(&l, lb, sizeof(lb));
	pbw_msg(&l, 1, &e);
	return send_input(s, &l, 4);
}

int aa_send_rotary(struct aa_session *s, int delta)
{
	uint8_t eb[24], lb[32];
	pbw e, l;

	pbw_init(&e, eb, sizeof(eb));
	pbw_uint(&e, 1, AA_KEY_ROTARY);
	pbw_int(&e, 2, delta);
	pbw_init(&l, lb, sizeof(lb));
	pbw_msg(&l, 1, &e);
	return send_input(s, &l, 6);
}

int aa_set_night(struct aa_session *s, int night)
{
	s->night = night;
	return sensor_update(s, AA_SENSOR_NIGHT);
}

int aa_set_driving(struct aa_session *s, int restricted)
{
	s->driving = restricted;
	return sensor_update(s, AA_SENSOR_DRIVING_STATUS);
}

int aa_set_location(struct aa_session *s, const struct aa_location *loc)
{
	s->loc = *loc;
	return sensor_update(s, AA_SENSOR_LOCATION);
}

int aa_set_speed(struct aa_session *s, int speed_mms)
{
	s->speed_mms = speed_mms;
	return sensor_update(s, AA_SENSOR_SPEED);
}

int aa_set_rpm(struct aa_session *s, int rpm)
{
	s->rpm = rpm;
	return sensor_update(s, AA_SENSOR_RPM);
}

int aa_set_headlight(struct aa_session *s, int state)
{
	s->headlight = state;
	return sensor_update(s, AA_SENSOR_LIGHT);
}

int aa_set_low_fuel(struct aa_session *s, int low)
{
	s->low_fuel = low;
	return sensor_update(s, AA_SENSOR_FUEL);
}

int aa_set_gear(struct aa_session *s, int gear)
{
	s->gear = gear;
	return sensor_update(s, AA_SENSOR_GEAR);
}

int aa_set_parking_brake(struct aa_session *s, int on)
{
	s->parking_brake = on;
	return sensor_update(s, AA_SENSOR_PARKING_BRAKE);
}

static void tls_suites(struct aa_session *s)
{
	const int *all = mbedtls_ssl_list_ciphersuites();
	int pass, i, n = 0;

	for (pass = 0; pass < 2; pass++) {
		for (i = 0; all[i] && n < TLS_SUITES - 1; i++) {
			int chacha = strstr(mbedtls_ssl_get_ciphersuite_name(all[i]), "CHACHA20") != NULL;

			if (chacha ? !pass && s->cfg.tls_chacha : pass && s->cfg.tls_chacha != 2)
				s->suites[n++] = all[i];
		}
	}
	s->suites[n] = 0;
	mbedtls_ssl_conf_ciphersuites(&s->conf, s->suites);
}

struct aa_session *aa_new(const struct aa_config *cfg, const struct aa_io *io, const char *cert_pem,
			  const char *key_pem)
{
	struct aa_session *s = calloc(1, sizeof(*s));
	int rc;

	if (!s)
		return NULL;
	s->cfg = *cfg;
	s->io = *io;
	s->have = 1u << AA_SENSOR_DRIVING_STATUS | 1u << AA_SENSOR_NIGHT;
	mbedtls_ssl_init(&s->ssl);
	mbedtls_ssl_config_init(&s->conf);
	mbedtls_ctr_drbg_init(&s->drbg);
	mbedtls_entropy_init(&s->entropy);
	mbedtls_x509_crt_init(&s->cert);
	mbedtls_pk_init(&s->key);

	rc = mbedtls_entropy_add_source(&s->entropy, entropy_cb, s, 32, MBEDTLS_ENTROPY_SOURCE_STRONG);
	if (!rc)
		rc = mbedtls_ctr_drbg_seed(&s->drbg, mbedtls_entropy_func, &s->entropy,
					   (const unsigned char *)"mmi3g-aa", 8);
	if (rc) {
		tls_err(s, "drbg seed", rc);
		goto fail;
	}
	rc = mbedtls_x509_crt_parse(&s->cert, (const unsigned char *)cert_pem, strlen(cert_pem) + 1);
	if (rc) {
		tls_err(s, "cert parse", rc);
		goto fail;
	}
	rc = mbedtls_pk_parse_key(&s->key, (const unsigned char *)key_pem, strlen(key_pem) + 1, NULL, 0,
				  mbedtls_ctr_drbg_random, &s->drbg);
	if (rc) {
		tls_err(s, "key parse", rc);
		goto fail;
	}
	rc = mbedtls_ssl_config_defaults(&s->conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM,
					 MBEDTLS_SSL_PRESET_DEFAULT);
	if (rc) {
		tls_err(s, "ssl config", rc);
		goto fail;
	}
	mbedtls_ssl_conf_authmode(&s->conf, MBEDTLS_SSL_VERIFY_NONE);
	mbedtls_ssl_conf_rng(&s->conf, mbedtls_ctr_drbg_random, &s->drbg);
	tls_suites(s);
	mbedtls_ssl_conf_min_tls_version(&s->conf, MBEDTLS_SSL_VERSION_TLS1_2);
	mbedtls_ssl_conf_max_tls_version(&s->conf, MBEDTLS_SSL_VERSION_TLS1_2);
	rc = mbedtls_ssl_conf_own_cert(&s->conf, &s->cert, &s->key);
	if (!rc)
		rc = mbedtls_ssl_setup(&s->ssl, &s->conf);
	if (rc) {
		tls_err(s, "ssl setup", rc);
		goto fail;
	}
	mbedtls_ssl_set_bio(&s->ssl, s, bio_send, bio_recv, NULL);
	return s;
fail:
	aa_free(s);
	return NULL;
}

void aa_free(struct aa_session *s)
{
	int i;

	if (!s)
		return;
	mbedtls_ssl_free(&s->ssl);
	mbedtls_ssl_config_free(&s->conf);
	mbedtls_ctr_drbg_free(&s->drbg);
	mbedtls_entropy_free(&s->entropy);
	mbedtls_x509_crt_free(&s->cert);
	mbedtls_pk_free(&s->key);
	buf_free(&s->stream);
	buf_free(&s->tls_in);
	buf_free(&s->tls_out);
	for (i = 0; i < AA_CH_MAX; i++)
		buf_free(&s->ch[i].rx);
	free(s->scratch);
	free(s);
}

int aa_start(struct aa_session *s)
{
	uint8_t v[4] = { 0, 1, 0, 1 };

	if (s->cfg.version_minor > 0)
		v[3] = (uint8_t)s->cfg.version_minor;
	s->state = ST_VERSION;
	aalog(s, "sending version request 1.%u", v[3]);
	return send_msg(s, AA_CH_CONTROL, 0, 0, MSG_VERSION_REQUEST, v, sizeof(v));
}
