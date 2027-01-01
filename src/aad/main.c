#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "aa.h"
#include "audio.h"
#include "avclock.h"
#include "feed.h"
#include "feedrm.h"
#include "focus.h"
#include "media.h"
#include "ch5.h"
#include "wheel.h"
#include "rgi.h"
#include "gps.h"
#include "iom.h"
#include "player.h"
#include "stall.h"
#include "starter.h"
#include "usb.h"

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

#define TCP_NODELAY 0x01
#define HMI_PORT 37001
#define XFER_SIZE 16384
#define RECONNECT_MS 5000
#define IDR_RETRY_MS 2000
#define IOM_WANT_IDR "/fs/tmpfs/aa_want_idr"
#define IOM_PICTURE "/fs/tmpfs/aa_picture"
#define PAUSE_FILE "/fs/tmpfs/aa_pause"
#define CROP_FILE "/fs/tmpfs/aa_vcrop"
#define PAD_FILE "/fs/tmpfs/aa_vpad"
#define RESTART_FILE "/fs/tmpfs/aa_restart"
#define FILM_FILE "/fs/tmpfs/film_video"
#define ACK_MAX_MS 1000
#define ACK_PACE_MS 150
#define ACK_POLL_MS 5
#define GPS_RETRY_MS 10000
#define GPS_STALE_US 5000000
#define GRAPH_RESTART_MS 10000
#define KEY_WINDOW_US 500000
#define KEY_QUIET_US 300000
#define KEY_CHANGED 64
#define TURN_FILE "/fs/tmpfs/aa_turn"
#define TURN_MAX 8
#define MEDIA_CONN 20
#define PLAY_HELD 1
#define PLAY_ASKED 2
#define SRC_WAIT_MS 30000
#define SRC_LOAD_MS 180000
#define SRC_LINGER_MS 1500
#define HOLD_MS 180000
#define HOLD_FRESH_MS 6000
#define PHONE_WAIT_MS 20000
#define CAR_WAIT_MS 5000
#define HOLD_PACKAGE "START_RECLAIM"
#define EARLY_TICK_MS 1000
#define TRAIL_SWITCH "/HBpersistence/aa_trail"
#define TRAIL_FILE "/HBpersistence/aad_trail.log"
#define TRAIL_OLD "/HBpersistence/aad_trail.old"
#define TRAIL_MAX 131072
#define WHEEL_FILE "/HBpersistence/aa_wheel"
#define WHEEL_STALE_US 2000000ULL
#define WHEEL_SEND_US 500000ULL
#define STAMP_MOD 100000000L

enum { CAR_POS = 1 << 0, CAR_SPEED = 1 << 1, CAR_LIGHT = 1 << 3, CAR_FUEL = 1 << 4,
       CAR_GEAR = 1 << 5, CAR_ALT = 1 << 6, CAR_MOVING = 1 << 7, CAR_VELOCITY = 1 << 2 };

static struct {
	pthread_mutex_t aa_lock;
	struct aa_session *aa;

	const char *tcp;
	int sock;
	int wake[2];

	const char *feed_path;
	long long feed_size;
	unsigned pad_ms;
	int focus;
	uint64_t idr_req_us;
	unsigned idr_min_ms;
	unsigned ack_lag_ms;
	int fps_code;
	unsigned pad_bytes;
	int vlog;
	int aud;
	unsigned pause_ms;
	unsigned pause_after_s;
	uint64_t pause_at_us;
	uint64_t pause_until_us;
	int pause_wait_idr;
	int pause_armed;
	unsigned warm_s;
	int warm_armed;
	uint64_t warm_at_us;
	uint64_t vr_start_us;
	uint64_t vr_last_ts;
	uint64_t vr_ts0;
	int64_t vr_min_delay;
	unsigned vr_frames;
	int idr_cycle;
	unsigned jump_ms;
	uint64_t ack_wait_us;
	uint64_t ack_log_us;
	unsigned acks_held;
	unsigned acks_forced;
	unsigned iom_idrs;
	unsigned ack_aus;
	unsigned meter_ms;
	uint64_t meter_us;
	unsigned meter_aus;
	int total_backlog;
	int tls_chacha;

	int hmi_fd;
	pthread_mutex_t hmi_lock;
	int shown;
	int autoshow;
	int phone_wait;
	uint64_t phone_wait_us;

	const char *gps_dev;
	int gps_open;
	uint64_t gps_fix_us;
	unsigned car_have;
	int version_minor;
	int alt_m;
	int driving;
	int speed_mms;
	int light;
	int low_fuel;
	const char *ch5_dev;
	int ch5_open;
	int reverse;
	int moving;
	struct wheel wheel;
	uint64_t wheel_us;
	uint64_t wheel_sent_us;
	int wheel_saved;

	const char *graph_type;
	const char *output;
	const char *url;
	pthread_mutex_t graph_lock;
	pthread_cond_t graph_cond;
	int graph_want;
	int graph_lent;
	int graph_busy;
	int video_started;
	int quiet;
	int linked;
	int announced;
	int pictured;
	volatile int closing;
	int graph_fd;
	uint64_t restart_us;
	int dump_fd;
	int level;
	unsigned crop_w;
	int crop_l;
	unsigned long video_bytes;

	struct audio_cfg audio;
	int audio_off;
	int voice_session;
	int mic_open;
	int native;
	int media_flow;
	int media_conn;
	volatile int play_held;
	uint64_t src_ask_us;
	int src_answered;
	uint64_t src_drop_us;
	int src_loading;
	const char *joy;
	int keymap[32];
	int key_hold;
	uint64_t key_us;
	uint64_t pic_us;
	unsigned key_n;
	int turn_mode;
	uint64_t turn_read_us;
	unsigned key_first_ms;
	unsigned key_first_n;
	unsigned key_big_ms;
	unsigned key_big_n;
} g;

static struct {
	pthread_mutex_t lock;
	pthread_cond_t cond;
	int known;
	int rhd;
	char model[32];
} car = { PTHREAD_MUTEX_INITIALIZER };

static pthread_mutex_t play_lock = PTHREAD_MUTEX_INITIALIZER;

static int play_take(int to)
{
	int was;

	pthread_mutex_lock(&play_lock);
	was = g.play_held;
	g.play_held = to;
	pthread_mutex_unlock(&play_lock);
	return was;
}

static uint64_t now_us(void *ctx)
{
	struct timespec ts;

	(void)ctx;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static pthread_mutex_t trail_lock = PTHREAD_MUTEX_INITIALIZER;
static int trail_fd = -1;
static long trail_len;

static void trail_open(void)
{
	if (access(TRAIL_SWITCH, F_OK))
		return;
	trail_fd = open(TRAIL_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (trail_fd >= 0)
		trail_len = lseek(trail_fd, 0, SEEK_END);
}

static void trail(const char *line, int len)
{
	pthread_mutex_lock(&trail_lock);
	if (trail_fd >= 0 && trail_len + len > TRAIL_MAX) {
		close(trail_fd);
		rename(TRAIL_FILE, TRAIL_OLD);
		trail_fd = open(TRAIL_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		trail_len = 0;
	}
	if (trail_fd >= 0) {
		stall_trail(pthread_self());
		if (write(trail_fd, line, len) == len)
			trail_len += len;
		fsync(trail_fd);
		stall_trail(0);
	}
	pthread_mutex_unlock(&trail_lock);
}

void logmsg(const char *fmt, ...)
{
	char msg[300], line[340];
	va_list ap;
	uint64_t t = now_us(NULL);
	int len;

	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	len = snprintf(line, sizeof(line), "%lu.%03lu %s\n", (unsigned long)(t / 1000000),
		       (unsigned long)(t / 1000 % 1000), msg);
	fputs(line, stdout);
	fflush(NULL);
	if (trail_fd >= 0)
		trail(line, len);
}

static void log_cb(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("aa: %s", msg);
}

static int entropy(void *ctx, uint8_t *buf, size_t len)
{
	static uint32_t x;
	struct timespec ts;
	int fd = open("/dev/random", O_RDONLY | O_NONBLOCK);
	size_t i;

	(void)ctx;
	if (fd >= 0) {
		ssize_t n = read(fd, buf, len);

		close(fd);
		if (n == (ssize_t)len)
			return 0;
	}
	for (i = 0; i < len; i++) {
		clock_gettime(CLOCK_MONOTONIC, &ts);
		x ^= (uint32_t)ts.tv_nsec + (uint32_t)(uintptr_t)&ts + i * 2654435761u;
		x = x * 1103515245u + 12345u;
		x ^= x >> 13;
		buf[i] ^= (uint8_t)(x >> 7);
	}
	return 0;
}

static int send_cb(void *ctx, const uint8_t *data, size_t len)
{
	size_t done = 0;

	(void)ctx;
	if (g.sock < 0)
		return usb_send(data, len);
	while (done < len) {
		ssize_t n = send(g.sock, data + done, len - done, 0);

		if (n <= 0) {
			logmsg("send failed: %s", strerror(errno));
			return -1;
		}
		done += n;
	}
	return (int)len;
}

static void session_wake(void)
{
	uint8_t b = 1;

	if (g.wake[1] >= 0)
		(void)write(g.wake[1], &b, 1);
}

static void due_min(uint64_t *best, uint64_t t)
{
	if (t && (!*best || t < *best))
		*best = t;
}

static int src_limit_ms(void)
{
	return g.src_loading || g.quiet ? SRC_LOAD_MS : SRC_WAIT_MS;
}

static uint64_t next_tick_us(uint64_t now)
{
	uint64_t best = 0;

	pthread_mutex_lock(&g.aa_lock);
	if (g.aa)
		due_min(&best, aa_next_tick_us(g.aa));
	if (g.ack_wait_us)
		due_min(&best, now + ACK_POLL_MS * 1000ULL);
	if (g.meter_ms)
		due_min(&best, g.meter_us + (uint64_t)g.meter_ms * 1000ULL);
	if (g.key_us)
		due_min(&best, g.key_us + KEY_WINDOW_US);
	if (g.native) {
		if (g.src_ask_us)
			due_min(&best, g.src_ask_us + src_limit_ms() * 1000ULL);
		if (g.src_drop_us)
			due_min(&best, g.src_drop_us);
	}
	if (g.warm_at_us)
		due_min(&best, g.warm_at_us);
	pthread_mutex_unlock(&g.aa_lock);
	return best;
}

static int recv_cb(uint8_t *buf, size_t len)
{
	ssize_t n;

	if (g.sock < 0) {
		stall_step(STALL_MAIN, "session: receive", 0);
		n = usb_recv(buf, len);
		stall_step(STALL_MAIN, "session: work", 1);
		return n;
	}
	{
		fd_set rs;
		struct timeval tv, *tvp = NULL;
		uint64_t now = now_us(NULL), due = next_tick_us(now);
		int maxfd = g.sock, r;

		FD_ZERO(&rs);
		FD_SET(g.sock, &rs);
		if (g.wake[0] >= 0) {
			FD_SET(g.wake[0], &rs);
			if (g.wake[0] > maxfd)
				maxfd = g.wake[0];
		}
		if (due) {
			uint64_t rem = due > now ? due - now : 0;

			tv.tv_sec = (long)(rem / 1000000ULL);
			tv.tv_usec = (long)(rem % 1000000ULL);
			tvp = &tv;
		}
		stall_step(STALL_MAIN, "session: receive", 0);
		r = select(maxfd + 1, &rs, NULL, NULL, tvp);
		stall_step(STALL_MAIN, "session: work", 1);
		if (r < 0)
			return errno == EINTR ? 0 : -1;
		if (g.wake[0] >= 0 && FD_ISSET(g.wake[0], &rs)) {
			uint8_t drain[32];

			while (read(g.wake[0], drain, sizeof(drain)) > 0)
				;
		}
		if (r == 0 || !FD_ISSET(g.sock, &rs))
			return 0;
	}
	n = recv(g.sock, buf, len, 0);
	if (n <= 0)
		logmsg("connection %s", n ? strerror(errno) : "closed");
	return n > 0 ? (int)n : -1;
}

static int tcp_open(const char *hostport)
{
	struct sockaddr_in a;
	char host[64], *port;
	int one = 1;

	snprintf(host, sizeof(host), "%s", hostport);
	port = strrchr(host, ':');
	if (!port)
		return -1;
	*port++ = 0;
	g.sock = socket(AF_INET, SOCK_STREAM, 0);
	if (g.sock < 0)
		return -1;
	memset(&a, 0, sizeof(a));
	a.sin_len = sizeof(a);
	a.sin_family = AF_INET;
	a.sin_port = htons(atoi(port));
	a.sin_addr.s_addr = inet_addr(host);
	if (connect(g.sock, (struct sockaddr *)&a, sizeof(a)) < 0) {
		logmsg("connect %s: %s", hostport, strerror(errno));
		close(g.sock);
		g.sock = -1;
		return -1;
	}
	setsockopt(g.sock, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
	logmsg("connected to %s", hostport);
	return 0;
}

static void request_graph(void)
{
	pthread_mutex_lock(&g.graph_lock);
	g.graph_want = !g.closing;
	pthread_cond_signal(&g.graph_cond);
	pthread_mutex_unlock(&g.graph_lock);
}

static void video_rate(uint64_t ts)
{
	uint64_t t = now_us(NULL);
	int64_t d = (int64_t)(t - ts);

	if (!g.vr_start_us || ts < g.vr_last_ts) {
		g.vr_start_us = t;
		g.vr_min_delay = d;
		g.vr_frames = 0;
		g.vr_ts0 = ts;
	}
	g.vr_last_ts = ts;
	if (d < g.vr_min_delay)
		g.vr_min_delay = d;
	g.vr_frames++;
	if (t - g.vr_start_us >= 5000000ULL) {
		logmsg("video: phone %u frames in %u ms of its time, %u ms of ours; delay %d ms over the session minimum",
		       g.vr_frames, (unsigned)((ts - g.vr_ts0) / 1000), (unsigned)((t - g.vr_start_us) / 1000),
		       (int)((d - g.vr_min_delay) / 1000));
		g.vr_start_us = t;
		g.vr_frames = 0;
		g.vr_ts0 = ts;
	}
}

static void request_idr(void);

static int pause_video(const uint8_t *p, size_t n)
{
	uint64_t t = now_us(NULL);

	if (!g.pause_ms)
		return 0;
	if (!g.pause_armed && g.video_started == 2) {
		g.pause_armed = 1;
		g.pause_at_us = t + (uint64_t)g.pause_after_s * 1000000;
	}
	if ((g.pause_at_us && t >= g.pause_at_us) || !access(PAUSE_FILE, F_OK)) {
		unlink(PAUSE_FILE);
		g.pause_at_us = 0;
		g.pause_until_us = t + (uint64_t)g.pause_ms * 1000;
		g.pause_wait_idr = 0;
		logmsg("video: pausing for %u ms to drain the DSP", g.pause_ms);
	}
	if (g.pause_until_us && t < g.pause_until_us)
		return 1;
	if (g.pause_until_us) {
		g.pause_until_us = 0;
		g.pause_wait_idr = 1;
		logmsg("video: resuming, asking for an IDR");
		request_idr();
	}
	if (g.pause_wait_idr) {
		if (!feed_has_idr(p, n) && feed_has_picture(p, n))
			return 1;
		if (feed_has_idr(p, n)) {
			g.pause_wait_idr = 0;
			logmsg("video: IDR after the pause");
		}
	}
	return 0;
}

static const uint8_t aud[6] = { 0, 0, 0, 1, 0x09, 0xf0 };

static void key_report(void)
{
	if (!g.key_us)
		return;
	if (g.key_first_n)
		logmsg("key: changed picture after %u ms (%u B), largest %u B after %u ms, %u keys", g.key_first_ms,
		       g.key_first_n, g.key_big_n, g.key_big_ms, g.key_n);
	else
		logmsg("key: no changed picture within %u ms, %u keys", (unsigned)((now_us(NULL) - g.key_us) / 1000),
		       g.key_n);
	g.key_us = 0;
}

static void key_tick(void)
{
	if (g.key_us && now_us(NULL) - g.key_us > KEY_WINDOW_US)
		key_report();
}

static void key_picture(size_t n)
{
	uint64_t t = now_us(NULL);

	key_tick();
	if (n <= KEY_CHANGED)
		return;
	g.pic_us = t;
	if (!g.key_us)
		return;
	if (!g.key_first_n) {
		g.key_first_ms = (unsigned)((t - g.key_us) / 1000);
		g.key_first_n = (unsigned)n;
	}
	if (n > g.key_big_n) {
		g.key_big_ms = (unsigned)((t - g.key_us) / 1000);
		g.key_big_n = (unsigned)n;
	}
}

static void key_sent(uint64_t t)
{
	key_tick();
	if (g.key_us) {
		g.key_n++;
		return;
	}
	if (t - g.pic_us < KEY_QUIET_US)
		return;
	g.key_us = t;
	g.key_n = 1;
	g.key_first_n = g.key_big_n = 0;
	g.key_first_ms = g.key_big_ms = 0;
	session_wake();
}

static int hmi_age(long stamp)
{
	struct timespec ts;
	long now;

	if (stamp < 0)
		return -1;
	clock_gettime(CLOCK_REALTIME, &ts);
	now = (long)(((uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000) % STAMP_MOD);
	return (int)((now - stamp + STAMP_MOD) % STAMP_MOD);
}

static void video_cb(void *ctx, const uint8_t *p, size_t n, uint64_t ts)
{
	static uint8_t *buf, *crop;
	static size_t cap, crop_cap;
	size_t m, pad;

	(void)ctx;
	if (g.level && n > 7 && p[0] == 0 && p[1] == 0 && p[2] == 0 && p[3] == 1 && (p[4] & 0x1f) == 7 &&
	    p[7] > g.level)
		((uint8_t *)p)[7] = (uint8_t)g.level;
	if (n > 4 && p[0] == 0 && p[1] == 0 && p[2] == 0 && p[3] == 1 && (p[4] & 0x1f) == 7) {
		char hex[2 * 64 + 1];
		size_t i, k = n < 64 ? n : 64;

		for (i = 0; i < k; i++)
			sprintf(hex + 2 * i, "%02x", p[i]);
		logmsg("video codec config, %u bytes: %s", (unsigned)n, hex);
	}
	g.video_bytes += n;
	if (g.dump_fd >= 0)
		write(g.dump_fd, p, n);
	if (pause_video(p, n))
		return;
	if (ts) {
		video_rate(ts);
		g.meter_aus++;
		key_picture(n);
	}
	if (g.vlog)
		logmsg("vau %u B ts %u ms delay %d ms", (unsigned)n, (unsigned)(ts / 1000),
		       ts && g.vr_start_us ? (int)(((int64_t)(now_us(NULL) - ts) - g.vr_min_delay) / 1000) : -1);
	if (g.crop_w && !feed_has_picture(p, n)) {
		if (crop_cap < n + FEED_CROP_EXTRA) {
			uint8_t *b = realloc(crop, n + FEED_CROP_EXTRA);

			if (b) {
				crop = b;
				crop_cap = n + FEED_CROP_EXTRA;
			}
		}
		if (crop_cap >= n + FEED_CROP_EXTRA && (m = feed_crop(p, n, g.crop_w, g.crop_l, crop)) > 0) {
			logmsg("video: SPS cropped to %u wide, left %d", g.crop_w, g.crop_l);
			p = crop;
			n = m;
		}
	}
	pad = g.pad_bytes > n + FEED_SEI_LEN ? g.pad_bytes - n - FEED_SEI_LEN : 0;
	if (g.aud)
		pad += sizeof(aud);
	if (ts && cap < n + FEED_SEI_LEN + pad) {
		uint8_t *b = realloc(buf, n + FEED_SEI_LEN + pad);

		if (b) {
			buf = b;
			cap = n + FEED_SEI_LEN + pad;
		}
	}
	if (ts && cap >= n + FEED_SEI_LEN + pad && feed_has_picture(p, n)) {
		m = feed_ts_sei(buf, ts);
		m += feed_pad_sei(buf + m, g.aud ? pad - sizeof(aud) : pad);
		memcpy(buf + m, p, n);
		m += n;
		if (g.aud) {
			memcpy(buf + m, aud, sizeof(aud));
			m += sizeof(aud);
		}
		feedrm_put(buf, m);
	} else {
		feedrm_put(p, n);
	}
	if (g.video_started == 1 && feedrm_ready()) {
		g.video_started = 2;
		request_graph();
	}
}

static void hmi_send(const char *line)
{
	pthread_mutex_lock(&g.hmi_lock);
	if (g.hmi_fd >= 0)
		send(g.hmi_fd, line, strlen(line), 0);
	pthread_mutex_unlock(&g.hmi_lock);
}

static void phone_wait_end(const char *why)
{
	if (!g.phone_wait)
		return;
	g.phone_wait = 0;
	logmsg("hold: the MMI stops waiting for a phone, %s", why);
	hmi_send("WAIT 0\n");
}

static int phone_wait_ms(void)
{
	uint64_t now = now_us(NULL);

	if (!g.phone_wait)
		return 0;
	if (now >= g.phone_wait_us) {
		phone_wait_end("none came");
		return 0;
	}
	return (int)((g.phone_wait_us - now) / 1000) + 1;
}

static void nav_text(char *dst, size_t cap, const char *src)
{
	size_t i;

	for (i = 0; i + 1 < cap && src[i]; i++)
		dst[i] = (unsigned char)src[i] < 0x20 ? ' ' : src[i];
	dst[i] = 0;
}

static void nav_line(int kind, const char *line)
{
	static char last[5][300];

	if (kind < 0) {
		memset(last, 0, sizeof(last));
		return;
	}
	if (!strcmp(last[kind], line))
		return;
	if (kind == 0)
		memset(last, 0, sizeof(last));
	snprintf(last[kind], sizeof(last[kind]), "%s", line);
	hmi_send(line);
}

static const char *tab_field(char **p)
{
	char *s = *p, *e = strchr(s, '\t');

	if (e) {
		*e = 0;
		*p = e + 1;
	} else {
		*p = s + strlen(s);
	}
	return s;
}

static void media_player(const char *line)
{
	char buf[720], *p = buf;
	const char *song, *artist, *album;
	int state, seconds;

	if (sscanf(line, "AAM STATE %d %d", &state, &seconds) == 2) {
		player_position(seconds);
	} else if (!strncmp(line, "AAM META ", 9)) {
		snprintf(buf, sizeof(buf), "%s", line + 9);
		seconds = atoi(tab_field(&p));
		song = tab_field(&p);
		artist = tab_field(&p);
		album = tab_field(&p);
		player_meta(song, artist, album, seconds);
	}
}

static void media_line(void *ctx, const char *line)
{
	char buf[720];

	(void)ctx;
	if (!strncmp(line, "AAM ", 4)) {
		media_player(line);
		return;
	}
	snprintf(buf, sizeof(buf), "%s\n", line);
	hmi_send(buf);
}

static void media_cb(void *ctx, int ch, int id, const uint8_t *data, size_t len)
{
	media_decode(ch, id, data, len, media_line, ctx);
}

static void media_request(const char *line)
{
	char path[512];
	int action, start, r = -1, kind = media_parse_request(line, &action, &start, path, sizeof(path));

	if (kind < 0)
		return;
	logmsg("hmi > %s", line);
	pthread_mutex_lock(&g.aa_lock);
	if (g.aa && kind == 'G')
		r = aa_media_get(g.aa, path, start);
	else if (g.aa)
		r = aa_media_input(g.aa, action, path);
	pthread_mutex_unlock(&g.aa_lock);
	if (r < 0)
		hmi_send("AAB NONE\n");
}

static void nav_turn(const uint8_t *rgi, int n, const char *road)
{
	char line[300], text[100];
	int i, len = snprintf(line, sizeof(line), "NAVTURN ");

	for (i = 0; i < n; i++)
		len += snprintf(line + len, sizeof(line) - len, i ? ",%u" : "%u", rgi[i]);
	nav_text(text, sizeof(text), road);
	snprintf(line + len, sizeof(line) - len, " %s\n", text);
	nav_line(1, line);
}

static void nav_cb(void *ctx, const struct aa_nav *nav)
{
	static struct aa_nav turn;
	static int rht = 1, dist = -1;
	char line[160], text[120];
	uint8_t rgi[RGI_MAX];

	(void)ctx;
	if (nav->has & AA_NAV_STATUS) {
		snprintf(line, sizeof(line), "NAVSTATUS %d\n", nav->status);
		nav_line(0, line);
		if (nav->status == AA_NAV_REROUTING)
			nav_turn(rgi, rgi_recalc(rgi), "");
		if (nav->status != AA_NAV_ACTIVE)
			memset(&turn, 0, sizeof(turn));
	}
	if (nav->has & AA_NAV_TURN) {
		if (nav->maneuver != turn.maneuver || strcmp(nav->road, turn.road))
			dist = -1;
		turn = *nav;
	}
	if (nav->has & AA_NAV_DIST)
		dist = nav->dist_m;
	if ((nav->has & AA_NAV_TURN) || ((nav->has & AA_NAV_DIST) && rgi_is_destination(turn.maneuver))) {
		rgi_road(turn.maneuver, turn.exit, turn.angle, turn.road, text, sizeof(text));
		nav_turn(rgi, rgi_maneuver(turn.maneuver, turn.exit, turn.angle, dist, &rht, rgi), text);
	}
	if (nav->has & AA_NAV_DIST) {
		snprintf(line, sizeof(line), "NAVDIST %d\n", nav->dist_m);
		nav_line(2, line);
	}
	if (nav->has & AA_NAV_DEST) {
		snprintf(line, sizeof(line), "NAVDEST %d %d\n", nav->dest_m, nav->dest_s);
		nav_line(3, line);
	}
	if (nav->has & AA_NAV_ROAD) {
		nav_text(text, sizeof(text), nav->cur_road);
		snprintf(line, sizeof(line), "NAVROAD %s\n", text);
		nav_line(4, line);
	}
}

static void shown(int on)
{
	if (on == g.shown)
		return;
	g.shown = on;
	logmsg("display %s", on ? "android auto" : "stock");
	pthread_mutex_lock(&g.aa_lock);
	g.focus = on;
	if (g.aa)
		aa_video_focus(g.aa, on);
	pthread_mutex_unlock(&g.aa_lock);
}

static int start_graph(void)
{
	int fd, rc;

	fd = iom_create_graph(g.graph_type, "mmi3gaa", 0);
	logmsg("iom create %s: %d %s", g.graph_type, fd, fd < 0 ? strerror(errno) : "");
	if (fd < 0)
		return fd;
	if (g.output) {
		rc = iom_attach_output(fd, g.output);
		logmsg("iom output %s: %d %s", g.output, rc, rc < 0 ? strerror(errno) : "");
	}
	feedrm_probe();
	rc = iom_attach_input(fd, g.url, 1);
	logmsg("iom attach %s: %d %s", g.url, rc, rc < 0 ? strerror(errno) : "");
	rc = iom_play(fd);
	logmsg("iom play: %d %s", rc, rc < 0 ? strerror(errno) : "");
	return fd;
}

static void stop_graph(void)
{
	pthread_mutex_lock(&g.graph_lock);
	g.graph_want = 0;
	while (g.graph_busy)
		pthread_cond_wait(&g.graph_cond, &g.graph_lock);
	if (g.graph_fd >= 0) {
		feedrm_release();
		iom_stop(g.graph_fd);
		close(g.graph_fd);
		g.graph_fd = -1;
		logmsg("iom stopped");
	}
	pthread_mutex_unlock(&g.graph_lock);
}

static void *graph_thread(void *arg)
{
	int fd;

	(void)arg;
	pthread_mutex_lock(&g.graph_lock);
	for (;;) {
		while (!g.graph_want)
			pthread_cond_wait(&g.graph_cond, &g.graph_lock);
		g.graph_want = 0;
		if (g.graph_fd >= 0 || g.closing)
			continue;
		g.graph_busy = 1;
		pthread_mutex_unlock(&g.graph_lock);
		fd = start_graph();
		pthread_mutex_lock(&g.graph_lock);
		g.graph_busy = 0;
		g.graph_fd = fd;
		pthread_cond_broadcast(&g.graph_cond);
	}
	return NULL;
}

static void source_want(int on)
{
	g.src_drop_us = 0;
	if (!on) {
		g.src_drop_us = now_us(NULL) + SRC_LINGER_MS * 1000ULL;
		return;
	}
	if (player_wanted() == 1 || g.src_ask_us)
		return;
	logmsg("source: the phone plays, asking the MMI for the Android Auto source");
	g.src_loading = 0;
	g.src_answered = 0;
	g.src_ask_us = now_us(NULL);
	hmi_send("SRC 1\n");
}

static void tap(int k);

static void media_conn(int up, const char *why)
{
	pthread_mutex_lock(&g.aa_lock);
	if (g.media_conn != up)
		logmsg("source: the media connection is %s (%s)", up ? "up" : "down", why);
	g.media_conn = up;
	if (!up) {
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	if (play_take(0) && g.aa) {
		logmsg("player: the media connection is up, the phone gets the audio focus");
		aa_audio_focus(g.aa, AA_FOCUS_GAIN);
		if (!g.media_flow && g.audio.media_playkey)
			tap(g.audio.media_playkey);
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void media_am(const char *line)
{
	char ev[16];
	int conn = 0;

	if (sscanf(line, "AM %15s %d", ev, &conn) != 2 || conn != MEDIA_CONN)
		return;
	if (!strcmp(ev, "START"))
		media_conn(1, line);
	else if (!strcmp(ev, "STOP") || !strcmp(ev, "PAUSE") || !strcmp(ev, "ERROR"))
		media_conn(0, line);
}

static void media_read(void)
{
	int send = 0;

	if (g.play_held != PLAY_HELD)
		return;
	pthread_mutex_lock(&play_lock);
	if (g.play_held == PLAY_HELD) {
		g.play_held = PLAY_ASKED;
		send = 1;
	}
	pthread_mutex_unlock(&play_lock);
	if (send) {
		logmsg("player: io-media reads, asking the MMI for the media connection");
		hmi_send("PLAYS\n");
	}
}

static void source_answer(const char *s)
{
	if (!strcmp(s, "AUDIO")) {
		media_conn(1, "the MMI's answer");
		return;
	}
	pthread_mutex_lock(&g.aa_lock);
	if (!g.src_ask_us) {
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	g.src_answered = 1;
	if (!strcmp(s, "LOADING")) {
		if (!g.src_loading)
			logmsg("source: the MMI has not loaded the Android Auto source yet, it selects it when it has");
		g.src_loading = 1;
	} else if (!strcmp(s, "OK")) {
		logmsg("source: the MMI selects Android Auto");
		g.src_loading = 0;
		g.src_ask_us = now_us(NULL);
		session_wake();
	} else if (!strcmp(s, "SELECTED")) {
		logmsg("source: Android Auto is the MMI's source already");
		g.src_ask_us = 0;
	} else if (!strcmp(s, "FAIL")) {
		logmsg("source: the MMI does not select Android Auto, the phone loses the media focus");
		g.src_ask_us = 0;
		g.src_drop_us = 0;
		if (g.aa)
			aa_audio_focus(g.aa, AA_FOCUS_LOSS);
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void source_played(void)
{
	if (!g.src_ask_us)
		return;
	logmsg("source: Android Auto plays %u ms after the MMI's answer", (unsigned)((now_us(NULL) - g.src_ask_us) / 1000));
	g.src_ask_us = 0;
}

static void source_tick(void)
{
	uint64_t now = now_us(NULL);
	int limit = src_limit_ms();

	if (g.src_ask_us && now - g.src_ask_us > limit * 1000ULL) {
		logmsg("source: backstop, the MMI %s in %d ms, the phone loses the media focus",
		       g.src_answered ? "did not make the player play" : "did not answer", limit);
		g.src_ask_us = 0;
		g.src_drop_us = 0;
		aa_audio_focus(g.aa, AA_FOCUS_LOSS);
		hmi_send("SRC 0\n");
	}
	if (g.src_drop_us && now >= g.src_drop_us) {
		g.src_drop_us = 0;
		if (g.media_flow) {
			logmsg("source: the phone released the media focus but still plays, source kept");
		} else {
			logmsg("source: the phone released the media focus, the MMI may go back to the source before");
			g.src_ask_us = 0;
			hmi_send("SRC 0\n");
		}
	}
}

static void audio_cb(void *ctx, int channel, const uint8_t *p, size_t n, uint64_t ts)
{
	(void)ctx;
	(void)ts;
	if (g.native && channel == AA_CH_MEDIA_AUDIO && !g.media_flow) {
		g.media_flow = 1;
		source_want(1);
		player_playing(1);
	}
	audio_put(audio_stream_of(channel), p, n);
}

static int media_focus_cb(void *ctx)
{
	(void)ctx;
	if (g.native)
		source_want(1);
	return 0;
}

static void audio_state(int stream, int playing, int voice)
{
	logmsg("audio %d %s%s", stream, playing ? "playing" : "idle", voice ? " (voice)" : "");
	focus_active(voice && stream == AUDIO_SPEECH ? FOCUS_VOICE : stream, playing);
}

static void voice_route(void)
{
	audio_voice(AUDIO_SPEECH, g.voice_session || g.mic_open);
}

static void mic_cb(const uint8_t *pcm, size_t len, uint64_t ts)
{
	pthread_mutex_lock(&g.aa_lock);
	if (g.aa)
		aa_send_mic(g.aa, pcm, len, ts);
	pthread_mutex_unlock(&g.aa_lock);
}

static void focus_hmi_line(const char *line)
{
	logmsg("hmi < %.*s", (int)strcspn(line, "\n"), line);
	hmi_send(line);
}

static void event_cb(void *ctx, const char *what, int value)
{
	(void)ctx;
	logmsg("event %s %d", what, value);
	if (!strcmp(what, "discovery"))
		usb_kept();
	else if (!strcmp(what, "video_focus_request")) {
		if (value == AA_VIDEO_NATIVE || value == AA_VIDEO_NATIVE_TRANSIENT)
			hmi_send("HIDE\n");
	}
	else if (!strcmp(what, "audio_focus")) {
		if (g.native && value == 4)
			source_want(0);
	}
	else if (!strcmp(what, "audio_stop")) {
		if (g.native && value == AA_CH_MEDIA_AUDIO && g.media_flow) {
			g.media_flow = 0;
			player_playing(0);
		}
		audio_end(audio_stream_of(value));
	}
	else if (!strcmp(what, "mic")) {
		g.mic_open = value;
		voice_route();
		focus_active(FOCUS_MIC, value);
		audio_mic(value);
	} else if (!strcmp(what, "voice_session")) {
		g.voice_session = value == 1;
		voice_route();
	}
	if (!strcmp(what, "video_start") && g.graph_type && !g.video_started) {
		g.video_started = 1;
		if (strcmp(g.url + (strncmp(g.url, "file:", 5) ? 0 : 5), g.feed_path) || feedrm_ready()) {
			g.video_started = 2;
			request_graph();
		}
	}
}

static uint64_t wall_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_REALTIME, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void set_location(struct aa_location *loc)
{
	if (!loc->time_ms)
		loc->time_ms = wall_ms();
	if (g.aa)
		aa_set_location(g.aa, loc);
}

static void *gps_thread(void *arg)
{
	static uint8_t rec[4096];
	struct gps gps;
	unsigned long fixes = 0;
	int fd, err = 0;

	(void)arg;
	for (;;) {
		fd = open(g.gps_dev, O_RDONLY);
		if (fd < 0) {
			if (errno != err)
				logmsg("gps: open %s: %s", g.gps_dev, strerror(errno));
			if (errno == EAGAIN)
				return NULL;
			err = errno;
			delay(GPS_RETRY_MS);
			continue;
		}
		logmsg("gps: reading %s", g.gps_dev);
		err = 0;
		memset(&gps, 0, sizeof(gps));
		g.gps_open = 1;
		for (;;) {
			ssize_t n = read(fd, rec, sizeof(rec));

			if (n <= 0) {
				logmsg("gps: read: %s", n ? strerror(errno) : "end of file");
				break;
			}
			if (gps_record(&gps, rec, n) != 1)
				continue;
			if (!fixes++ || !(fixes % 600))
				logmsg("gps: fix %ld %ld (1e-7 deg) acc %lu mm, %d sv, %lu fixes", (long)gps.loc.lat_e7,
				       (long)gps.loc.lon_e7, (unsigned long)gps.loc.accuracy_mm, gps.num_sv, fixes);
			pthread_mutex_lock(&g.aa_lock);
			g.gps_fix_us = now_us(NULL);
			g.car_have |= CAR_POS;
			set_location(&gps.loc);
			pthread_mutex_unlock(&g.aa_lock);
		}
		g.gps_open = 0;
		close(fd);
		delay(GPS_RETRY_MS);
	}
	return NULL;
}

#define CH5_WATCH (1u << 3 | 1u << 6 | 1u << 7 | 1u << 14)
#define CH5_LOG_MAX 3000
#define POS_SPEED_MAX 10000

static void ch5_log_raw(struct ch5 *c)
{
	static unsigned lines;
	char hex[CH5_RAW_MAX * 3 + 1];
	unsigned tag, i;

	for (tag = 0; tag < CH5_TAGS; tag++) {
		unsigned bit = 1u << tag;

		if (!(c->raw_changed & bit))
			continue;
		if ((c->raw_new & bit) || ((CH5_WATCH & bit) && lines < CH5_LOG_MAX)) {
			for (i = 0; i < c->raw_len[tag]; i++)
				snprintf(hex + i * 3, 4, " %02x", c->raw[tag][i]);
			hex[i * 3] = 0;
			logmsg("ch5: tag %u%s%s", tag, c->raw_new & bit ? " first" : "", hex);
			lines++;
		}
	}
	c->raw_new = 0;
	c->raw_changed = 0;
}

static int wheels_live(void)
{
	return g.wheel_us && now_us(NULL) - g.wheel_us < WHEEL_STALE_US;
}

static int car_moving(void)
{
	return wheels_live() ? g.wheel.rolling : g.moving;
}

static int car_gear(void)
{
	if (g.reverse)
		return AA_GEAR_REVERSE;
	return g.car_have & CAR_MOVING && !car_moving() ? AA_GEAR_PARK : AA_GEAR_DRIVE;
}

static void send_moving(void)
{
	if (g.aa) {
		aa_set_gear(g.aa, car_gear());
		aa_set_parking_brake(g.aa, !car_moving());
	}
}

static void wheel_load(void)
{
	char b[16];
	int fd = open(WHEEL_FILE, O_RDONLY);
	ssize_t n = fd < 0 ? -1 : read(fd, b, sizeof(b) - 1);

	if (fd >= 0)
		close(fd);
	if (n <= 0)
		return;
	b[n] = 0;
	n = atoi(b);
	if (n >= WHEEL_UM_MIN && n <= WHEEL_UM_MAX)
		g.wheel.um = g.wheel_saved = (int)n;
	logmsg("wheel: %d um a pulse from " WHEEL_FILE, g.wheel.um);
}

static void wheel_save(int um)
{
	char b[16];
	int fd, n;

	if (!um || abs(um - g.wheel_saved) <= g.wheel_saved / 50)
		return;
	logmsg("wheel: %d um a pulse, was %d", um, g.wheel_saved);
	g.wheel_saved = um;
	fd = open(WHEEL_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return;
	n = snprintf(b, sizeof(b), "%d\n", um);
	if (write(fd, b, n) != n)
		logmsg("wheel: write " WHEEL_FILE ": %s", strerror(errno));
	close(fd);
}

static void wheel_update(const struct ch5 *c)
{
	int rolling, speed, um, first;
	uint64_t now = now_us(NULL);

	pthread_mutex_lock(&g.aa_lock);
	first = !wheels_live();
	rolling = g.wheel.rolling;
	wheel_add(&g.wheel, c->wheel_mask, c->wheel, c->wheel_ts);
	g.wheel_us = now;
	if (first || rolling != g.wheel.rolling) {
		g.car_have |= CAR_MOVING | CAR_GEAR;
		logmsg("wheel: %s", g.wheel.rolling ? "rolling" : "standing");
		send_moving();
	}
	speed = wheel_speed(&g.wheel);
	if (speed >= 0 && now - g.wheel_sent_us >= WHEEL_SEND_US) {
		g.wheel_sent_us = now;
		g.car_have |= CAR_SPEED;
		if (speed != g.speed_mms) {
			g.speed_mms = speed;
			if (g.aa)
				aa_set_speed(g.aa, speed);
		}
	}
	um = g.wheel.um;
	pthread_mutex_unlock(&g.aa_lock);
	wheel_save(um);
}

#define CH5_QUEUE 64

static struct {
	pthread_mutex_t lock;
	pthread_cond_t cond;
	unsigned head, n, dropped;
	uint16_t len[CH5_QUEUE];
	uint8_t rec[CH5_QUEUE][CH5_RECORD_MAX];
} ch5q = { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static void ch5_handle(struct ch5 *ch5, const uint8_t *rec, size_t n)
{
	int changed = ch5_record(ch5, rec, n);

	if (changed <= 0)
		return;
	if (changed & CH5_RAW)
		ch5_log_raw(ch5);
	if (changed & CH5_WHEEL)
		wheel_update(ch5);
	if (changed & CH5_OUTSIDE_TEMP)
		logmsg("ch5: outside temperature raw 0x%02x", ch5->outside_temp_raw);
	if (changed & CH5_REVERSE) {
		logmsg("ch5: reverse %d", ch5->reverse);
		pthread_mutex_lock(&g.aa_lock);
		g.reverse = ch5->reverse;
		g.car_have |= CAR_GEAR;
		if (g.aa)
			aa_set_gear(g.aa, car_gear());
		pthread_mutex_unlock(&g.aa_lock);
	}
}

static void *ch5_worker(void *arg)
{
	static uint8_t rec[CH5_RECORD_MAX];
	struct ch5 ch5;
	unsigned dropped;
	size_t n;

	(void)arg;
	memset(&ch5, 0, sizeof(ch5));
	wheel_load();
	for (;;) {
		pthread_mutex_lock(&ch5q.lock);
		while (!ch5q.n)
			pthread_cond_wait(&ch5q.cond, &ch5q.lock);
		n = ch5q.len[ch5q.head];
		memcpy(rec, ch5q.rec[ch5q.head], n);
		ch5q.head = (ch5q.head + 1) % CH5_QUEUE;
		ch5q.n--;
		dropped = ch5q.dropped;
		ch5q.dropped = 0;
		pthread_mutex_unlock(&ch5q.lock);
		if (dropped)
			logmsg("ch5: %u records dropped, handling fell behind", dropped);
		ch5_handle(&ch5, rec, n);
	}
	return NULL;
}

static void ch5_push(const uint8_t *rec, size_t n)
{
	unsigned i;

	pthread_mutex_lock(&ch5q.lock);
	if (ch5q.n == CH5_QUEUE) {
		ch5q.head = (ch5q.head + 1) % CH5_QUEUE;
		ch5q.n--;
		ch5q.dropped++;
	}
	i = (ch5q.head + ch5q.n) % CH5_QUEUE;
	memcpy(ch5q.rec[i], rec, n);
	ch5q.len[i] = (uint16_t)n;
	ch5q.n++;
	pthread_cond_signal(&ch5q.cond);
	pthread_mutex_unlock(&ch5q.lock);
}

static void *ch5_thread(void *arg)
{
	static uint8_t rec[CH5_RECORD_MAX];
	pthread_t t;
	int fd, err = 0;

	(void)arg;
	pthread_create(&t, NULL, ch5_worker, NULL);
	for (;;) {
		fd = open(g.ch5_dev, O_RDONLY);
		if (fd < 0) {
			if (errno != err)
				logmsg("ch5: open %s: %s", g.ch5_dev, strerror(errno));
			err = errno;
			delay(GPS_RETRY_MS);
			continue;
		}
		logmsg("ch5: reading %s", g.ch5_dev);
		err = 0;
		g.ch5_open = 1;
		for (;;) {
			ssize_t n = read(fd, rec, sizeof(rec));

			if (n <= 6) {
				if (n < 0)
					logmsg("ch5: read: %s", strerror(errno));
				break;
			}
			ch5_push(rec, (size_t)n);
		}
		g.ch5_open = 0;
		close(fd);
		delay(100);
	}
	return NULL;
}

static void hmi_pos_speed(long cms)
{
	if (cms < 0 || cms > POS_SPEED_MAX)
		return;
	if (wheels_live()) {
		wheel_calibrate(&g.wheel, (int)cms * 10);
		if (g.wheel.um)
			return;
	}
	if (g.car_have & CAR_VELOCITY)
		return;
	g.speed_mms = (int)cms * 10;
	g.car_have |= CAR_SPEED;
	if (g.aa)
		aa_set_speed(g.aa, g.speed_mms);
}

static void hmi_pos(const long *v)
{
	static unsigned long n;
	struct aa_location loc;
	int lat = (int)v[0], lon = (int)v[1], heading = (int)v[2];

	if (!lat && !lon)
		return;
	hmi_pos_speed(v[3]);
	if (!n++ || !(n % 60))
		logmsg("pos: %d %d heading %d speed %ld rel 0x%lx car %d mm/s (%lu)", lat, lon, heading, v[3],
		       (unsigned long)v[4], g.car_have & CAR_SPEED ? g.speed_mms : -1, n);
	if (g.gps_fix_us && now_us(NULL) - g.gps_fix_us < GPS_STALE_US)
		return;
	memset(&loc, 0, sizeof(loc));
	loc.lat_e7 = (int32_t)((int64_t)lat * 3600000000LL / 4294967296LL);
	loc.lon_e7 = (int32_t)((int64_t)lon * 3600000000LL / 4294967296LL);
	if (g.car_have & CAR_ALT) {
		loc.altitude_cm = g.alt_m * 100;
		loc.has = AA_LOC_ALTITUDE;
	}
	loc.bearing_e6 = ((256 - heading) & 255) * 1406250;
	loc.has |= AA_LOC_BEARING;
	if (g.car_have & CAR_SPEED) {
		loc.speed_mms = g.speed_mms;
		loc.has |= AA_LOC_SPEED;
	}
	g.car_have |= CAR_POS;
	set_location(&loc);
}

static void car_line(const char *line)
{
	char key[8];
	long v[5] = { 0, 0, 0, 0, 0 };
	const char *p = line;
	char *e;
	int i, n = 0;

	while (*p && *p != ' ' && n < (int)sizeof(key) - 1)
		key[n++] = *p++;
	key[n] = 0;
	for (i = 0; i < 5 && *p; i++) {
		v[i] = strtol(p, &e, 10);
		if (e == p)
			break;
		p = e;
	}
	pthread_mutex_lock(&g.aa_lock);
	if (!strcmp(key, "POS")) {
		hmi_pos(v);
	} else if (!strcmp(key, "ALT")) {
		g.alt_m = (int)v[0];
		g.car_have |= CAR_ALT;
	} else if (!strcmp(key, "DRIVE")) {
		g.driving = v[0] != 0;
		if (g.aa)
			aa_set_driving(g.aa, g.driving);
	} else if (!strcmp(key, "SPEED")) {
		g.speed_mms = (int)(v[0] * 2500 / 9);
		g.car_have |= CAR_SPEED | CAR_VELOCITY;
		if (g.aa)
			aa_set_speed(g.aa, g.speed_mms);
	} else if (!strcmp(key, "FUEL")) {
		g.low_fuel = v[0] != 0;
		g.car_have |= CAR_FUEL;
		if (g.aa)
			aa_set_low_fuel(g.aa, g.low_fuel);
	} else if (!strcmp(key, "MOVING")) {
		g.moving = v[0] != 0;
		g.car_have |= CAR_MOVING | CAR_GEAR;
		send_moving();
	} else if (!strcmp(key, "LIGHT")) {
		g.light = v[0] != 0;
		g.car_have |= CAR_LIGHT;
		if (g.aa) {
			aa_set_headlight(g.aa, g.light ? 2 : 1);
			aa_set_night(g.aa, g.light);
		}
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void car_state(struct aa_session *aa)
{
	aa_set_night(aa, g.light);
	aa_set_driving(aa, g.driving);
	if (g.car_have & CAR_SPEED)
		aa_set_speed(aa, g.speed_mms);
	if (g.car_have & CAR_LIGHT)
		aa_set_headlight(aa, g.light ? 2 : 1);
	if (g.car_have & CAR_FUEL)
		aa_set_low_fuel(aa, g.low_fuel);
	if (g.car_have & CAR_GEAR)
		aa_set_gear(aa, car_gear());
	if (g.car_have & CAR_MOVING)
		aa_set_parking_brake(aa, !car_moving());
}

static unsigned car_sensors(void)
{
	unsigned m = 0;

	if (g.gps_open || g.car_have & CAR_POS)
		m |= 1u << AA_SENSOR_LOCATION;
	if (g.car_have & CAR_SPEED)
		m |= 1u << AA_SENSOR_SPEED;
	if (g.car_have & CAR_LIGHT)
		m |= 1u << AA_SENSOR_LIGHT;
	if (g.car_have & CAR_FUEL)
		m |= 1u << AA_SENSOR_FUEL;
	if (g.ch5_open || g.car_have & CAR_GEAR)
		m |= 1u << AA_SENSOR_GEAR;
	if (g.car_have & CAR_MOVING)
		m |= 1u << AA_SENSOR_PARKING_BRAKE;
	return m;
}

static unsigned tune(const char *path, unsigned v);

static void turn_mode(uint64_t t)
{
	static const char *const names[] = { "rotary, clicks in one event", "rotary, one event per click",
					     "D-pad down and up" };
	int m;

	if (g.turn_read_us && t - g.turn_read_us < 1000000)
		return;
	g.turn_read_us = t;
	m = (int)tune(TURN_FILE, 0);
	if (m > 2)
		m = 0;
	if (m != g.turn_mode)
		logmsg("turns: mode %d (%s)", m, names[m]);
	g.turn_mode = m;
}

static void tap(int k)
{
	aa_send_key(g.aa, k, 1);
	aa_send_key(g.aa, k, 0);
}

static void media_skip(void)
{
	if (!g.native || !player_wanted())
		return;
	player_flush();
}

static void player_command(int cmd)
{
	pthread_mutex_lock(&g.aa_lock);
	if (g.aa) {
		switch (cmd) {
		case PLAYER_PLAY:
			source_played();
			if (!g.media_conn) {
				play_take(PLAY_HELD);
				logmsg("player: play before the media connection, the phone's audio focus waits for it");
				if (player_reading())
					media_read();
				break;
			}
			aa_audio_focus(g.aa, AA_FOCUS_GAIN);
			if (!g.media_flow && g.audio.media_playkey)
				tap(g.audio.media_playkey);
			break;
		case PLAYER_PAUSE:
			play_take(0);
			aa_audio_focus(g.aa, AA_FOCUS_LOSS_TRANSIENT);
			break;
		case PLAYER_STOP:
		case PLAYER_CLOSED:
			play_take(0);
			aa_audio_focus(g.aa, AA_FOCUS_LOSS);
			break;
		case PLAYER_NEXT:
			tap(AA_KEY_NEXT);
			break;
		case PLAYER_PREV:
			tap(AA_KEY_PREV);
			break;
		}
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void hmi_key(char type, int code, int a, int b, long stamp)
{
	uint64_t t0 = now_us(NULL), t1;
	int age = hmi_age(stamp), sent = 0;

	pthread_mutex_lock(&g.aa_lock);
	if (!g.aa) {
		pthread_mutex_unlock(&g.aa_lock);
		logmsg("key %c %d %d %d: no session", type, code, a, b);
		return;
	}
	if (type == 'T') {
		int n = b <= 0 ? 1 : b > TURN_MAX ? TURN_MAX : b, i;

		if (g.turn_mode == 2) {
			for (i = 0; i < n; i++) {
				aa_send_key(g.aa, a == 0 ? AA_KEY_DOWN : AA_KEY_UP, 1);
				aa_send_key(g.aa, a == 0 ? AA_KEY_DOWN : AA_KEY_UP, 0);
			}
		} else if (g.turn_mode == 1) {
			for (i = 0; i < n; i++)
				aa_send_rotary(g.aa, a == 0 ? 1 : -1);
		} else {
			aa_send_rotary(g.aa, a == 0 ? (b ? b : 1) : -(b ? b : 1));
		}
		sent = 1;
	} else if (type == 'P' || type == 'R') {
		int down = type == 'P', k = 0;

		if (code >= 0 && code < 32)
			k = g.keymap[code];
		if (k && g.key_hold) {
			aa_send_key(g.aa, k, down);
			sent = 1;
		} else if (k && down) {
			if (k == AA_KEY_NEXT || k == AA_KEY_PREV)
				media_skip();
			tap(k);
			sent = 1;
		}
	} else if (type == 'M' && g.joy[0] != '-') {
		static int cur;
		static uint64_t last;
		uint64_t t = now_us(NULL);
		int prev = cur, k = 0;
		char c = '-';

		cur = a;
		if (a >= 1 && a <= 8 && (int)strlen(g.joy) >= a && !(a == 8 && prev != 0) && t - last > 150000) {
			c = g.joy[a - 1];
			switch (c) {
			case 'U': k = AA_KEY_UP; break;
			case 'D': k = AA_KEY_DOWN; break;
			case 'L': k = AA_KEY_LEFT; break;
			case 'R': k = AA_KEY_RIGHT; break;
			}
		}
		logmsg("joy: %d -> %d %c", prev, a, k ? c : '-');
		if (k) {
			last = t;
			aa_send_key(g.aa, k, 1);
			aa_send_key(g.aa, k, 0);
			sent = 1;
		}
	}
	t1 = now_us(NULL);
	if (sent)
		key_sent(t1);
	pthread_mutex_unlock(&g.aa_lock);
	if (!sent)
		logmsg("key %c %d %d %d", type, code, a, b);
	else if (age < 0)
		logmsg("key %c %d %d %d: sent in %u.%u ms", type, code, a, b, (unsigned)((t1 - t0) / 1000),
		       (unsigned)((t1 - t0) / 100 % 10));
	else
		logmsg("key %c %d %d %d: %d ms in the HMI, sent in %u.%u ms", type, code, a, b, age,
		       (unsigned)((t1 - t0) / 1000), (unsigned)((t1 - t0) / 100 % 10));
	if (type == 'T')
		turn_mode(t1);
}

static void car_coding(const char *v)
{
	pthread_mutex_lock(&car.lock);
	car.rhd = v[0] == '1';
	snprintf(car.model, sizeof(car.model), "%s", v[0] && v[1] ? v + 2 : "");
	car.known = 1;
	pthread_cond_signal(&car.cond);
	pthread_mutex_unlock(&car.lock);
}

static void car_await(void)
{
	struct timespec t;
	int rc = 0;

	clock_gettime(CLOCK_MONOTONIC, &t);
	t.tv_sec += CAR_WAIT_MS / 1000;
	pthread_mutex_lock(&car.lock);
	while (!car.known && !rc)
		rc = pthread_cond_timedwait(&car.cond, &car.lock, &t);
	if (car.known)
		logmsg("car: %s, driver on the %s", car.model[0] ? car.model : "model unknown", car.rhd ? "right" : "left");
	else
		logmsg("car: no coding from the HMI in %d ms, driver on the left", CAR_WAIT_MS);
	pthread_mutex_unlock(&car.lock);
}

static void hmi_line(char *line)
{
	if (line[0] == 'K' && line[1] == ' ') {
		char *p = line + 4, *e;
		int code = strtol(p, &e, 10), x = 0, y = 0;
		long stamp = -1;

		hmi_send(" ");
		if (*e)
			x = strtol(e, &e, 10);
		if (*e)
			y = strtol(e, &e, 10);
		if (*e)
			stamp = strtol(e, &e, 10);
		hmi_key(line[2], code, x, y, stamp);
	} else if (!strcmp(line, "QUIT")) {
		logmsg("hmi > QUIT");
		kill(getpid(), SIGTERM);
	} else if (!strncmp(line, "CAR ", 4)) {
		car_coding(line + 4);
	} else if (!strncmp(line, "SHOWN ", 6)) {
		shown(atoi(line + 6) != 0);
	} else if (!strncmp(line, "AM ", 3)) {
		logmsg("hmi > %s", line);
		media_am(line);
		focus_am(line);
	} else if (!strncmp(line, "SRC ", 4)) {
		source_answer(line + 4);
	} else if (line[0] == 'B' && line[1] == ' ') {
		media_request(line);
	} else {
		car_line(line);
	}
}

static void *hmi_thread(void *arg)
{
	(void)arg;
	for (;;) {
		struct sockaddr_in a;
		char line[600];
		int s, len = 0, one = 1;

		s = socket(AF_INET, SOCK_STREAM, 0);
		memset(&a, 0, sizeof(a));
		a.sin_len = sizeof(a);
		a.sin_family = AF_INET;
		a.sin_port = htons(HMI_PORT);
		a.sin_addr.s_addr = inet_addr("127.0.0.1");
		if (s < 0 || connect(s, (struct sockaddr *)&a, sizeof(a)) < 0) {
			if (s >= 0)
				close(s);
			delay(2000);
			continue;
		}
		setsockopt(s, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
		logmsg("connected to the HMI");
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = s;
		if (g.phone_wait)
			send(s, "WAIT 1\n", 7, 0);
		pthread_mutex_unlock(&g.hmi_lock);
		shown(0);
		pthread_mutex_lock(&g.aa_lock);
		if (g.announced)
			hmi_send("SESSION 1\n");
		if (g.announced && g.pictured)
			hmi_send("VIDEO 1\n");
		if (g.linked && g.src_ask_us && !g.src_answered) {
			logmsg("source: the phone asked before the HMI was connected, asking now");
			hmi_send("SRC 1\n");
		}
		pthread_mutex_unlock(&g.aa_lock);
		focus_hmi(1);
		for (;;) {
			char in[256];
			int i, n = recv(s, in, sizeof(in), 0);

			if (n <= 0)
				break;
			for (i = 0; i < n; i++)
				if (in[i] == '\n') {
					line[len] = 0;
					len = 0;
					stall_step(STALL_HMI, "line", 1);
					hmi_line(line);
					stall_step(STALL_HMI, "receive", 0);
				} else if (len < (int)sizeof(line) - 1) {
					line[len++] = in[i];
				}
		}
		logmsg("HMI disconnected");
		focus_hmi(0);
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = -1;
		pthread_mutex_unlock(&g.hmi_lock);
		close(s);
	}
	return NULL;
}

static void request_idr(void)
{
	if (g.idr_cycle)
		aa_video_focus(g.aa, 0);
	aa_video_focus(g.aa, 1);
}

static void release_acks(void)
{
	uint64_t t = now_us(NULL);
	unsigned lag = 0, dsp = 0, unread, age, n = aa_video_unacked(g.aa);
	int hold = 0;

	if (!n) {
		g.ack_wait_us = 0;
		return;
	}
	if (!g.ack_wait_us)
		g.ack_wait_us = t;
	if (g.ack_lag_ms) {
		lag = feedrm_lag();
		hold = lag >= g.ack_lag_ms && t - g.ack_wait_us < ACK_MAX_MS * 1000ULL;
	}
	if (!hold && g.ack_aus) {
		dsp = feedrm_undecoded(avclock_backlog(), &unread, &age);
		hold = dsp > g.ack_aus && t - g.ack_wait_us < ACK_PACE_MS * 1000ULL;
	}
	if (hold) {
		g.acks_held++;
		return;
	}
	if (t - g.ack_wait_us >= (g.ack_lag_ms ? ACK_MAX_MS : ACK_PACE_MS) * 1000ULL)
		g.acks_forced++;
	while (aa_video_unacked(g.aa))
		aa_video_ack(g.aa);
	g.ack_wait_us = 0;
	if (t - g.ack_log_us > 5000000ULL) {
		g.ack_log_us = t;
		logmsg("acks: reader lag %u ms, %u pictures in the DSP, held %u, forced %u", lag, dsp, g.acks_held,
		       g.acks_forced);
	}
}

static void meter(void)
{
	struct avmeter m;
	unsigned unread, age, n, span;
	uint64_t t = now_us(NULL);

	if (!g.meter_ms || t - g.meter_us < (uint64_t)g.meter_ms * 1000)
		return;
	span = (unsigned)((t - g.meter_us) / 1000);
	g.meter_us = t;
	avclock_meter(&m);
	if (m.samples && m.state && g.video_started == 2) {
		n = feedrm_undecoded(m.in_buf + m.cache + m.push, &unread, &age);
		logmsg("dsp: %u B queued (in %u cache %u push %u, max %u avg %u KB), %u+%u pictures, oldest %u ms; decoding %u%% "
		       "waiting for a frame %u%% idle %u%%; %u pictures in %u ms, dropped %u, last pts %d, channel %d, core %u%% "
		       "longest %u ms, %u polls %u ms apart at most",
		       m.in_buf + m.cache + m.push, m.in_buf, m.cache, m.push, m.max, m.sum_kb / m.samples, n, unread, age,
		       m.decode * 100 / m.samples, m.blocked * 100 / m.samples, m.idle * 100 / m.samples, g.meter_aus, span,
		       m.dropped, m.last_video_pts, m.chan, m.core * 100 / m.samples, m.longest, m.samples, m.gap);
	}
	g.meter_aus = 0;
}

static void car_config(struct aa_config *cfg)
{
	static char model[sizeof(car.model)];

	pthread_mutex_lock(&car.lock);
	strcpy(model, car.model);
	cfg->right_hand_drive = car.rhd;
	pthread_mutex_unlock(&car.lock);
	if (model[0])
		cfg->model = model;
}

static void session_state(void)
{
	if (!aa_established(g.aa))
		return;
	if (!g.linked) {
		g.linked = 1;
		if (g.native)
			player_session(1);
	}
	if (g.quiet || g.announced)
		return;
	g.announced = 1;
	hmi_send("SESSION 1\n");
	if (g.autoshow)
		hmi_send("SHOW\n");
}

static void run_session(void)
{
	struct aa_config cfg = { "Audi", "MMI 3G", 0, 140, 0, 0,
				   AA_FEAT_MEDIA_AUDIO | AA_FEAT_SPEECH_AUDIO | AA_FEAT_SYSTEM_AUDIO | AA_FEAT_MIC |
				   AA_FEAT_NAV_STATUS | AA_FEAT_MEDIA_STATUS | AA_FEAT_MEDIA_BROWSER, 800, 480 };
	struct aa_io io;

	memset(&io, 0, sizeof(io));
	io.send = send_cb;
	io.video = video_cb;
	io.audio = audio_cb;
	io.event = event_cb;
	io.nav = nav_cb;
	io.media = media_cb;
	io.media_focus = media_focus_cb;
	io.log = log_cb;
	io.now_us = now_us;
	io.entropy = entropy;
	io.defer_video_ack = (g.ack_lag_ms > 0 || g.ack_aus > 0) && g.tcp;

	car_config(&cfg);
	if (!g.audio.media_offer)
		cfg.features &= ~AA_FEAT_MEDIA_AUDIO;
	feedrm_reset();
	unlink(IOM_WANT_IDR);
	unlink(IOM_PICTURE);
	g.video_started = 0;
	g.graph_lent = 0;
	g.pictured = 0;
	pthread_mutex_lock(&g.aa_lock);
	g.linked = 0;
	g.focus = !g.quiet;
	cfg.hold_video = g.quiet;
	cfg.sensors = car_sensors();
	cfg.video_fps_code = g.fps_code;
	cfg.tls_chacha = g.tls_chacha;
	cfg.version_minor = g.version_minor;
	g.vr_start_us = 0;
	g.key_us = 0;
	g.pic_us = 0;
	g.meter_us = now_us(NULL);
	g.meter_aus = 0;
	g.ack_wait_us = 0;
	g.pause_armed = 0;
	g.warm_armed = 0;
	g.warm_at_us = 0;
	g.pause_at_us = g.pause_until_us = 0;
	g.pause_wait_idr = 0;
	if (g.crop_w && g.crop_w < cfg.touch_w)
		cfg.margin_w = cfg.touch_w - g.crop_w;
	logmsg("sensors 0x%x, car %s %s, driver on the %s", cfg.sensors, cfg.name, cfg.model,
	       cfg.right_hand_drive ? "right" : "left");
	g.aa = aa_new(&cfg, &io, aa_hu_cert, aa_hu_key);
	if (g.aa)
		car_state(g.aa);
	if (!g.aa || aa_start(g.aa) < 0) {
		logmsg("session init failed");
		aa_free(g.aa);
		g.aa = NULL;
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	pthread_mutex_unlock(&g.aa_lock);
	focus_session(1);
	avclock_active(1);

	for (;;) {
		uint8_t buf[XFER_SIZE];
		int n = recv_cb(buf, sizeof(buf));

		if (n < 0)
			break;
		pthread_mutex_lock(&g.aa_lock);
		if (n && aa_feed(g.aa, buf, n) < 0) {
			pthread_mutex_unlock(&g.aa_lock);
			logmsg("protocol error");
			break;
		}
		aa_tick(g.aa);
		session_state();
		if (feedrm_want_idr() && g.focus && now_us(NULL) - g.idr_req_us > IDR_RETRY_MS * 1000ULL) {
			g.idr_req_us = now_us(NULL);
			logmsg("feed: reader needs an IDR, %s", g.idr_cycle ? "cycling video focus" : "resending video focus");
			request_idr();
		}
		if (g.focus && !access(IOM_WANT_IDR, F_OK) &&
		    now_us(NULL) - g.idr_req_us > (uint64_t)g.idr_min_ms * 1000) {
			unlink(IOM_WANT_IDR);
			g.idr_req_us = now_us(NULL);
			g.iom_idrs++;
			logmsg("io-media is behind, asking for an IDR (%u)", g.iom_idrs);
			request_idr();
		}
		if (g.announced && !g.pictured && !access(IOM_PICTURE, F_OK)) {
			g.pictured = 1;
			logmsg("video: the first picture is on the screen");
			hmi_send("VIDEO 1\n");
		}
		phone_wait_ms();
		release_acks();
		meter();
		key_tick();
		if (g.native)
			source_tick();
		if (!aa_running(g.aa)) {
			pthread_mutex_unlock(&g.aa_lock);
			break;
		}
		pthread_mutex_unlock(&g.aa_lock);
		if (g.video_started == 2 && g.graph_fd >= 0 &&
		    (!access(RESTART_FILE, F_OK) || (g.warm_at_us && now_us(NULL) >= g.warm_at_us))) {
			unlink(RESTART_FILE);
			g.warm_at_us = 0;
			logmsg("video: restarting the graph so the DSP anchors on a fresh IDR");
			stop_graph();
			feedrm_take_lost();
			request_graph();
		}
		if (g.graph_lent && (g.shown || access(FILM_FILE, F_OK))) {
			g.graph_lent = 0;
			logmsg("video: the film is done with the decoder");
			feedrm_take_lost();
			request_graph();
		} else if (g.hmi_fd >= 0 && !g.shown && g.video_started == 2 && g.graph_fd >= 0 &&
			   !access(FILM_FILE, F_OK)) {
			g.graph_lent = 1;
			logmsg("video: a film takes the decoder");
			stop_graph();
			feedrm_take_lost();
		}
		if (g.warm_s && !g.warm_armed && g.video_started == 2 && g.graph_fd >= 0) {
			g.warm_armed = 1;
			g.warm_at_us = now_us(NULL) + (uint64_t)g.warm_s * 1000000;
		}
		if (feedrm_take_lost() && g.video_started == 2 && now_us(NULL) - g.restart_us > GRAPH_RESTART_MS * 1000ULL) {
			g.restart_us = now_us(NULL);
			logmsg("feed: io-media's reader closed mid-session, restarting the graph");
			stop_graph();
			feedrm_take_lost();
			request_graph();
		}
	}
	stall_step(STALL_MAIN, "end: aa_free", 1);
	if (g.announced)
		stall_ends++;
	pthread_mutex_lock(&g.aa_lock);
	aa_free(g.aa);
	g.aa = NULL;
	g.src_ask_us = 0;
	g.src_drop_us = 0;
	pthread_mutex_unlock(&g.aa_lock);
	g.video_started = 0;
	g.graph_lent = 0;
	g.media_flow = 0;
	stall_step(STALL_MAIN, "end: play_take", 1);
	play_take(0);
	stall_step(STALL_MAIN, "end: player_session", 1);
	player_session(0);
	stall_step(STALL_MAIN, "end: feedrm_stop", 1);
	feedrm_stop();
	stall_step(STALL_MAIN, "end: avclock_active", 1);
	avclock_active(0);
	stall_step(STALL_MAIN, "end: focus_session", 1);
	focus_session(0);
	g.voice_session = 0;
	g.mic_open = 0;
	stall_step(STALL_MAIN, "end: voice_route", 1);
	voice_route();
	stall_step(STALL_MAIN, "end: audio_flush_all", 1);
	audio_flush_all();
	stall_step(STALL_MAIN, "end: audio_stats", 1);
	audio_stats();
	logmsg("session ended, video bytes %lu", g.video_bytes);
}

static void *signal_thread(void *arg)
{
	sigset_t *set = arg;
	int sig = 0;

	while (sigwait(set, &sig) != 0)
		;
	stall_step(STALL_EXIT, "signal", 1);
	logmsg("signal %d, shutting down", sig);
	g.closing = 1;
	stall_step(STALL_EXIT, "feedrm_close", 1);
	feedrm_close();
	stall_step(STALL_EXIT, "SESSION 0", 1);
	if (g.announced)
		hmi_send("SESSION 0\n");
	stall_step(STALL_EXIT, "player_session", 1);
	player_session(0);
	stall_step(STALL_EXIT, "stop_graph", 1);
	stop_graph();
	stall_step(STALL_EXIT, "feedrm_detach", 1);
	feedrm_detach();
	stall_step(STALL_EXIT, "player_detach", 1);
	player_detach();
	stall_step(STALL_EXIT, "exit", 1);
	logmsg("aad exit");
	_exit(0);
	return NULL;
}

static unsigned tune(const char *path, unsigned v)
{
	FILE *f = fopen(path, "r");
	int n;

	if (f) {
		if (fscanf(f, "%d", &n) == 1 && n >= 0)
			v = n;
		fclose(f);
	}
	return v;
}

static void media_hold(void)
{
	long ms;

	if (!g.native || player_await(HOLD_FRESH_MS, 0) >= 0)
		return;
	logmsg("hold: Android Auto held back until MME asks for the player (media system not up)");
	ms = player_await(HOLD_FRESH_MS, HOLD_MS);
	if (ms < 0)
		logmsg("hold: backstop, MME did not ask for the player in %d ms, Android Auto starts without it", HOLD_MS);
	else
		logmsg("hold: MME asks for the player after %ld ms, Android Auto starts", ms);
}

static void early_release(void)
{
	pthread_mutex_lock(&g.aa_lock);
	g.quiet = 0;
	g.phone_wait_us = now_us(NULL) + PHONE_WAIT_MS * 1000ULL;
	if (g.src_ask_us)
		g.src_ask_us = now_us(NULL);
	logmsg("early: the unit has started, %s", g.aa ? "the phone gets the screen" : "no session yet");
	if (g.aa) {
		g.focus = 1;
		aa_video_release(g.aa);
		session_state();
	}
	pthread_mutex_unlock(&g.aa_lock);
	if (!g.tcp && !usb_present())
		phone_wait_end("none is connected");
}

static void *early_thread(void *arg)
{
	uint64_t t0 = now_us(NULL);

	(void)arg;
	while (starter_await(HOLD_PACKAGE, EARLY_TICK_MS) == STARTER_LIMIT && now_us(NULL) - t0 < HOLD_MS * 1000ULL) {
		pthread_mutex_lock(&g.aa_lock);
		if (g.aa)
			aa_tick(g.aa);
		pthread_mutex_unlock(&g.aa_lock);
	}
	early_release();
	return NULL;
}

static void early_start(void)
{
	pthread_t t;
	long ms = starter_await(HOLD_PACKAGE, 0);

	if (ms == STARTER_NONE)
		logmsg("early: the service starter does not answer for package %s", HOLD_PACKAGE);
	if (ms != STARTER_LIMIT)
		return;
	logmsg("early: linking to the phone while the unit starts, without video until package %s runs", HOLD_PACKAGE);
	g.quiet = 1;
	if (pthread_create(&t, NULL, early_thread, NULL))
		g.quiet = 0;
}

static int transport_open(void)
{
	if (g.tcp)
		return tcp_open(g.tcp);
	return usb_open();
}

static void transport_close(void)
{
	if (g.sock >= 0) {
		close(g.sock);
		g.sock = -1;
	} else if (!g.tcp) {
		usb_close();
	}
}

int main(int argc, char **argv)
{
	static char url[300];
	static sigset_t sigs;
	pthread_condattr_t ca;
	pthread_t t;
	int i, seconds = 0, meter_ms = -1;
	uint64_t start;

	trail_open();
	g.graph_type = "trackplayer";
	g.output = "mixer:DSPOUT_PCI1_RIPPER";
	g.url = NULL;
	g.feed_path = FEED_PATH;
	g.feed_size = FEED_SIZE;
	g.pad_ms = 1;
	g.crop_w = 720;
	g.idr_min_ms = 500;
	g.pause_after_s = 10;
	g.ack_lag_ms = 0;
	g.fps_code = 2;
	g.pad_bytes = 0;
	g.joy = "UURRDDDL";
	g.keymap[17] = AA_KEY_ENTER;
	g.keymap[15] = AA_KEY_BACK;
	g.keymap[9] = AA_KEY_HOME;
	g.keymap[11] = AA_KEY_MIC;
	g.keymap[16] = AA_KEY_TOGGLE_PLAY;
	g.keymap[5] = AA_KEY_NAV;
	g.keymap[2] = AA_KEY_MEDIA;
	g.keymap[18] = AA_KEY_MIC;
	g.keymap[21] = AA_KEY_MIC;
	g.keymap[13] = AA_KEY_PREV;
	g.keymap[14] = AA_KEY_NEXT;
	g.idr_cycle = 1;
	g.jump_ms = 150;
	g.meter_ms = 5000;
	g.crop_l = -1;
	g.gps_dev = "/dev/flexgps";
	g.ch5_dev = "/dev/ipc/ioc/ch5";
	g.graph_fd = -1;
	g.dump_fd = -1;
	g.hmi_fd = -1;
	g.sock = -1;
	g.wake[0] = g.wake[1] = -1;
	audio_defaults(&g.audio);
	if (audio_cfg_load(&g.audio, AUDIO_CFG_SAVED) > 0)
		logmsg("audio: settings from %s", AUDIO_CFG_SAVED);
	if (audio_cfg_load(&g.audio, AUDIO_CFG) > 0)
		logmsg("audio: settings from %s", AUDIO_CFG);
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-t") && i + 1 < argc)
			g.graph_type = argv[++i];
		else if (!strcmp(argv[i], "-T"))
			g.graph_type = NULL;
		else if (!strcmp(argv[i], "-o") && i + 1 < argc)
			g.output = argv[++i];
		else if (!strcmp(argv[i], "-O"))
			g.output = NULL;
		else if (!strcmp(argv[i], "-u") && i + 1 < argc)
			g.url = argv[++i];
		else if (!strcmp(argv[i], "-d") && i + 1 < argc)
			g.dump_fd = open(argv[++i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (!strcmp(argv[i], "-s") && i + 1 < argc)
			seconds = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-l") && i + 1 < argc)
			g.level = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-c") && i + 1 < argc)
			g.tcp = argv[++i];
		else if (!strcmp(argv[i], "-v"))
			g.autoshow = 1;
		else if (!strcmp(argv[i], "-g") && i + 1 < argc)
			g.gps_dev = argv[++i];
		else if (!strcmp(argv[i], "-G"))
			g.gps_dev = NULL;
		else if (!strcmp(argv[i], "-i") && i + 1 < argc)
			g.ch5_dev = argv[++i];
		else if (!strcmp(argv[i], "-N"))
			g.ch5_dev = NULL;
		else if (!strcmp(argv[i], "-p") && i + 1 < argc)
			g.feed_path = argv[++i];
		else if (!strcmp(argv[i], "-z") && i + 1 < argc)
			g.feed_size = strtoll(argv[++i], NULL, 0);
		else if (!strcmp(argv[i], "-Y") && i + 1 < argc)
			g.ack_lag_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-f") && i + 1 < argc)
			g.fps_code = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-Q") && i + 1 < argc)
			g.pause_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-K") && i + 1 < argc)
			g.warm_s = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-q") && i + 1 < argc)
			g.pause_after_s = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-U"))
			g.aud = 1;
		else if (!strcmp(argv[i], "-j") && i + 1 < argc)
			g.joy = argv[++i];
		else if (!strcmp(argv[i], "-H") && i + 1 < argc)
			g.keymap[9] = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-k") && i + 1 < argc) {
			const char *p = argv[++i];
			char *e;

			while (*p) {
				long c = strtol(p, &e, 10);

				if (*e != '=' || c < 0 || c >= 32)
					break;
				g.keymap[c] = strtol(e + 1, &e, 10);
				p = *e == ',' ? e + 1 : e;
			}
		}
		else if (!strcmp(argv[i], "-V"))
			g.vlog = 1;
		else if (!strcmp(argv[i], "-r"))
			g.key_hold = 1;
		else if (!strcmp(argv[i], "-n") && i + 1 < argc)
			g.version_minor = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-m") && i + 1 < argc)
			meter_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-B") && i + 1 < argc)
			g.ack_aus = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-E"))
			g.total_backlog = 1;
		else if (!strcmp(argv[i], "-C") && i + 1 < argc)
			g.tls_chacha = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-X") && i + 1 < argc)
			g.pad_bytes = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-F"))
			g.idr_cycle = 1;
		else if (!strcmp(argv[i], "-R"))
			g.idr_cycle = 0;
		else if (!strcmp(argv[i], "-J") && i + 1 < argc)
			g.jump_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-I") && i + 1 < argc)
			g.idr_min_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-W") && i + 1 < argc)
			g.crop_w = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-L") && i + 1 < argc)
			g.crop_l = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-P") && i + 1 < argc)
			g.pad_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-a") && i + 1 < argc) {
			if (audio_cfg_line(&g.audio, argv[++i]) < 0)
				logmsg("audio: unknown setting '%s'", argv[i]);
		} else if (!strcmp(argv[i], "-A"))
			g.audio_off = 1;
	}
	if (!g.url) {
		snprintf(url, sizeof(url), "file:%s", g.feed_path);
		g.url = url;
	}
	if (meter_ms >= 0)
		g.meter_ms = meter_ms;
	else if (g.vlog)
		g.meter_ms = 1000;
	g.crop_w = tune(CROP_FILE, g.crop_w);
	g.pad_ms = tune(PAD_FILE, g.pad_ms);

	signal(SIGPIPE, SIG_IGN);
	sigemptyset(&sigs);
	sigaddset(&sigs, SIGTERM);
	sigaddset(&sigs, SIGINT);
	sigaddset(&sigs, SIGHUP);
	pthread_sigmask(SIG_BLOCK, &sigs, NULL);
	pthread_mutex_init(&g.aa_lock, NULL);
	pthread_mutex_init(&g.graph_lock, NULL);
	pthread_cond_init(&g.graph_cond, NULL);
	pthread_mutex_init(&g.hmi_lock, NULL);
	pthread_condattr_init(&ca);
	pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
	pthread_cond_init(&car.cond, &ca);
	if (pipe(g.wake) == 0) {
		fcntl(g.wake[0], F_SETFL, O_NONBLOCK);
		fcntl(g.wake[1], F_SETFL, O_NONBLOCK);
	}
	feedrm_set_wake(session_wake);

	logmsg("aad starting: transport=%s graph=%s url=%s",
	       g.tcp ? g.tcp : "usb", g.graph_type ? g.graph_type : "-", g.url);
	logmsg("video crop %u wide, keys %s", g.crop_w, g.key_hold ? "as pressed and released" : "tapped on the press");
	turn_mode(now_us(NULL));
	if (feedrm_start(g.feed_path, g.feed_size, g.pad_ms) < 0)
		logmsg("feed %s failed", g.feed_path);
	feedrm_set_jump(g.jump_ms);
	logmsg("video acks held while io-media lags %u ms, IDR by %s, feed jump at %u ms", g.ack_lag_ms,
	       g.idr_cycle ? "focus cycle" : "focus resend", g.jump_ms);
	if (avclock_start() < 0)
		logmsg("avclock: no DSP debug area (%s)", strerror(errno));
	avclock_total(g.total_backlog);
	logmsg("DSP meter every %u ms, acks held above %u pictures in the DSP, in_buf published as %s", g.meter_ms,
	       g.ack_aus, g.total_backlog ? "the whole DSP backlog" : "the decoder's buffer");
	if (!g.audio_off) {
		struct focus_io fio = { focus_hmi_line, logmsg };
		int conn[FOCUS_SLOTS];

		for (i = 0; i < AUDIO_STREAMS; i++)
			conn[i] = !g.audio.out[i].dev[0] || !strcmp(g.audio.out[i].dev, "none") ? 0 : g.audio.out[i].conn;
		if (g.audio.out[AUDIO_SYSTEM].dev[0] == '=')
			conn[FOCUS_SYSTEM] = 0;
		conn[FOCUS_MIC] = g.audio.mic_conn;
		conn[FOCUS_VOICE] = g.audio.out[AUDIO_SPEECH].vconn;
		g.native = !strcmp(g.audio.out[AUDIO_MEDIA].dev, "iom");
		if (g.native) {
			struct player_io pio = { player_command, logmsg, media_read };

			conn[FOCUS_MEDIA] = 0;
			if (player_start(PLAYER_PATH, g.audio.iom_rate > 0 ? g.audio.iom_rate : g.audio.out[AUDIO_MEDIA].src_rate,
					 g.audio.out[AUDIO_MEDIA].voices, &pio) < 0)
				logmsg("player %s failed", PLAYER_PATH);
		}
		focus_init(conn, &fio);
		audio_start(&g.audio, audio_state, mic_cb);
	}
	pthread_create(&t, NULL, signal_thread, &sigs);
	pthread_create(&t, NULL, graph_thread, NULL);
	g.phone_wait = 1;
	g.phone_wait_us = UINT64_MAX;
	pthread_create(&t, NULL, hmi_thread, NULL);
	if (g.gps_dev)
		pthread_create(&t, NULL, gps_thread, NULL);
	if (g.ch5_dev)
		pthread_create(&t, NULL, ch5_thread, NULL);
	stall_start();
	if (!g.tcp && usb_start() < 0)
		return 1;
	audio_prio();
	early_start();
	car_await();

	start = now_us(NULL);
	for (;;) {
		if (seconds && now_us(NULL) - start > (uint64_t)seconds * 1000000)
			break;
		stall_step(STALL_MAIN, "waiting for the phone", 0);
		if (!g.quiet)
			media_hold();
		if (!g.quiet && g.phone_wait && g.phone_wait_us == UINT64_MAX) {
			g.phone_wait_us = now_us(NULL) + PHONE_WAIT_MS * 1000ULL;
			if (!g.tcp && !usb_present())
				phone_wait_end("none is connected");
		}
		if (transport_open() < 0) {
			if (g.tcp) {
				phone_wait_ms();
				delay(RECONNECT_MS);
			} else {
				int wait_ms = g.quiet ? EARLY_TICK_MS : phone_wait_ms();

				if (seconds) {
					uint64_t el = now_us(NULL) - start;
					uint64_t lim = (uint64_t)seconds * 1000000;
					uint64_t rem;

					if (el >= lim)
						break;
					rem = (lim - el) / 1000 + 1;
					wait_ms = rem > 2000000000ULL ? 2000000000 : (int)rem;
				}
				usb_wait(wait_ms);
			}
			continue;
		}
		stall_step(STALL_MAIN, "session: start", 1);
		run_session();
		if (!g.quiet)
			phone_wait_end("the session ended");
		stall_step(STALL_MAIN, "end: transport_close", 1);
		transport_close();
		stall_step(STALL_MAIN, "end: SESSION 0", 1);
		if (g.announced) {
			g.announced = 0;
			hmi_send("SESSION 0\n");
		}
		stall_step(STALL_MAIN, "end: nav_line", 1);
		nav_line(-1, "");
		stall_step(STALL_MAIN, "end: stop_graph", 1);
		stop_graph();
		stall_step(STALL_MAIN, "end: shown", 1);
		shown(0);
		stall_step(STALL_MAIN, "waiting for the phone", 0);
		if (g.tcp)
			delay(RECONNECT_MS);
	}
	if (!g.tcp)
		usb_stop();
	logmsg("aad exit");
	return 0;
}
