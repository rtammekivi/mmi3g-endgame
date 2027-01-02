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
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "airplay/airplay.h"
#include "cic/usb_iphone.h"
#include "cic/usb_qnx.h"
#include "common/cp_log.h"
#include "iap2/iap2.h"
#include "iap2/iap2_meta.h"

#include "audio.h"
#include "avcc.h"
#include "avclock.h"
#include "feed.h"
#include "feedrm.h"
#include "focus.h"
#include "gps.h"
#include "iom.h"
#include "nav.h"
#include "nmea.h"
#include "player.h"
#include "route.h"
#include "starter.h"
#include "voice.h"

#define TCP_NODELAY 0x01
#define HMI_PORT 37001
#define IOM_WANT_IDR "/fs/tmpfs/aa_want_idr"
#define IOM_PICTURE "/fs/tmpfs/aa_picture"
#define GPS_DEV "/dev/flexgps"
#define ICON(size) { size, size, true, icon##size, sizeof(icon##size) }
#define GRAPH_TYPE "trackplayer"
#define GRAPH_OUTPUT "mixer:DSPOUT_PCI1_RIPPER"
#define WIDTH 800
#define HEIGHT 480
#define WIDTH_MM 152
#define HEIGHT_MM 91
#define FPS 30
#define MEDIA_RATE 48000
#define VOICE_RATE 16000
#define MIC_MS 20
#define MIC_BYTES_MAX 1416
#define MEDIA_CONN 20
#define TICK_MS 100
#define OPEN_MS 30000
#define CONNECT_MS 45000
#define CAR_WAIT_MS 5000
#define SETTLE_MS 4000
#define GONE_MS 5000
#define START_MS 180000
#define CARPLAY_DIR "/HBpersistence/carplay"
#define RETRY_MS 30000
#define HIDE_MS 1000
#define LEAVE_MS 2000
#define LEFT_MS 500
#define IDR_MS 2000
#define IOM_IDR_MS 500
#define RESTART_MS 10000
#define SILENT_MS 2000
#define SRC_WAIT_MS 30000
#define SRC_LOAD_MS 180000
#define GPS_RETRY_MS 10000
#define GPS_SEND_MS 1000
#define JOY_MS 150
#define TILT 127
#define JOY_MAP "UURRDDDL"

enum { S_MAIN, S_ALT, S_HIGH, SLOTS };
enum { TO_NONE, TO_MEDIA, TO_VOICE };

struct slot {
	int to;
	int held;
	struct pcm_in in;
	int16_t *buf;
	size_t cap;
	uint64_t loud_ms;
};

static const uint8_t icon120[] = {
#include "icon120.inc"
};
static const uint8_t icon180[] = {
#include "icon180.inc"
};
static const struct airplay_oem_icon icons[] = { ICON(120), ICON(180) };

static struct {
	pthread_mutex_t lock;
	struct airplay_server *airplay;
	struct iap2_client *iap2;

	volatile int closing;
	volatile int link_closed;
	volatile int state;
	volatile int start_sent;
	volatile int location;
	volatile int call;
	volatile int mic_rate;
	volatile int voice_open;
	int announced;
	int pictured;

	pthread_mutex_t hmi_lock;
	int hmi_fd;
	volatile int shown;
	volatile int night;

	pthread_mutex_t car_lock;
	pthread_cond_t car_cond;
	int car_known;
	int rhd;

	pthread_mutex_t graph_lock;
	pthread_cond_t graph_cond;
	int graph_want;
	int graph_busy;
	int graph_fd;
	volatile int graph_asked;

	uint64_t ts_first;
	uint8_t *au;
	size_t au_cap;

	struct audio_cfg audio;
	pthread_mutex_t mix_lock;
	struct voice_mix mix;
	struct slot slot[SLOTS];
	struct resample mic_rs;
	int16_t mic_buf[VOICE_FRAMES];
	uint8_t mic_be[VOICE_FRAMES * 2];
	size_t mic_n;

	pthread_mutex_t src_lock;
	volatile int media_flow;
	volatile uint64_t media_ms;
	uint64_t src_ask_ms;
	int src_loading;
	int media_conn;
	int play_held;

	pthread_mutex_t phone_lock;
	struct cpl_now_playing np;
	struct route route;
} g = { PTHREAD_MUTEX_INITIALIZER };

static uint64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

void logmsg(const char *fmt, ...)
{
	char msg[400];
	uint64_t t = now_ms();
	va_list ap;

	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	printf("%lu.%03lu %s\n", (unsigned long)(t / 1000), (unsigned long)(t % 1000), msg);
	fflush(stdout);
}

static void log_sink(const char *line)
{
	puts(line);
	fflush(stdout);
}

int cicplay_stopping(void)
{
	return g.closing;
}

void cicplay_set_status(const char *s)
{
	logmsg("phone: %s", s);
}

static void hmi_send(const char *line)
{
	pthread_mutex_lock(&g.hmi_lock);
	if (g.hmi_fd >= 0)
		send(g.hmi_fd, line, strlen(line), 0);
	pthread_mutex_unlock(&g.hmi_lock);
}

static void hmi_say(const char *line)
{
	logmsg("hmi < %.*s", (int)strcspn(line, "\n"), line);
	hmi_send(line);
}

static int press(enum airplay_button button)
{
	int rc = -1;

	pthread_mutex_lock(&g.lock);
	if (g.airplay && airplay_button(g.airplay, button, true) == 0)
		rc = airplay_button(g.airplay, button, false);
	pthread_mutex_unlock(&g.lock);
	return rc;
}

static int graph_start(void)
{
	int fd = iom_create_graph(GRAPH_TYPE, "mmi3gaa", 0), rc;

	logmsg("iom create %s: %d %s", GRAPH_TYPE, fd, fd < 0 ? strerror(errno) : "");
	if (fd < 0)
		return fd;
	rc = iom_attach_output(fd, GRAPH_OUTPUT);
	logmsg("iom output %s: %d %s", GRAPH_OUTPUT, rc, rc < 0 ? strerror(errno) : "");
	feedrm_probe();
	rc = iom_attach_input(fd, "file:" FEED_PATH, 1);
	logmsg("iom attach %s: %d %s", FEED_PATH, rc, rc < 0 ? strerror(errno) : "");
	rc = iom_play(fd);
	logmsg("iom play: %d %s", rc, rc < 0 ? strerror(errno) : "");
	return fd;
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
		fd = graph_start();
		pthread_mutex_lock(&g.graph_lock);
		g.graph_busy = 0;
		g.graph_fd = fd;
		pthread_cond_broadcast(&g.graph_cond);
	}
	return NULL;
}

static void graph_request(void)
{
	pthread_mutex_lock(&g.graph_lock);
	g.graph_want = !g.closing;
	pthread_cond_broadcast(&g.graph_cond);
	pthread_mutex_unlock(&g.graph_lock);
}

static void graph_stop(void)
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

static void on_video_config(void *user, int type, enum airplay_video_codec codec, const uint8_t *rec, size_t len)
{
	uint8_t out[1024];
	size_t n;

	(void)user;
	if (type != AIRPLAY_STREAM_MAIN_SCREEN || codec != AIRPLAY_VIDEO_H264)
		return;
	n = avcc_annexb(rec, len, out, sizeof(out));
	if (!n) {
		logmsg("video: the phone's codec configuration (%u bytes) is not usable", (unsigned)len);
		return;
	}
	logmsg("video: H.264 profile %u level %u", rec[1], rec[3]);
	feedrm_put(out, n);
}

static void on_video_frame(void *user, int type, const uint8_t *p, size_t n, uint64_t ns)
{
	uint64_t us;
	size_t m;

	(void)user;
	if (type != AIRPLAY_STREAM_MAIN_SCREEN)
		return;
	if (!g.ts_first || ns < g.ts_first)
		g.ts_first = ns;
	us = (ns - g.ts_first) / 1000 + 1000000;
	if (g.au_cap < n + FEED_SEI_LEN) {
		uint8_t *b = realloc(g.au, n + FEED_SEI_LEN);

		if (!b)
			return;
		g.au = b;
		g.au_cap = n + FEED_SEI_LEN;
	}
	m = feed_ts_sei(g.au, us);
	memcpy(g.au + m, p, n);
	feedrm_put(g.au, m + n);
	if (!g.graph_asked && feedrm_ready()) {
		g.graph_asked = 1;
		graph_request();
	}
}

static int on_video_wanted(void *user, int type)
{
	(void)user;
	return type == AIRPLAY_STREAM_MAIN_SCREEN;
}

static void source_want(void)
{
	pthread_mutex_lock(&g.src_lock);
	if (player_wanted() != 1 && !g.src_ask_ms) {
		g.src_ask_ms = now_ms();
		g.src_loading = 0;
		hmi_say("SRC 1\n");
	}
	pthread_mutex_unlock(&g.src_lock);
}

static void source_fail(const char *why)
{
	logmsg("source: %s, the phone's media is paused", why);
	g.src_ask_ms = 0;
	press(AIRPLAY_BUTTON_PAUSE);
}

static void source_answer(const char *s)
{
	int fail = 0, play = 0;

	pthread_mutex_lock(&g.src_lock);
	if (!strcmp(s, "AUDIO")) {
		g.media_conn = 1;
		play = g.play_held && !g.media_flow;
		g.play_held = 0;
	} else if (!strcmp(s, "LOADING")) {
		g.src_loading = 1;
	} else if (!strcmp(s, "OK") && g.src_ask_ms) {
		g.src_loading = 0;
		g.src_ask_ms = now_ms();
	} else if (!strcmp(s, "SELECTED")) {
		g.src_ask_ms = 0;
	} else if (!strcmp(s, "FAIL")) {
		fail = g.src_ask_ms != 0;
	}
	pthread_mutex_unlock(&g.src_lock);
	if (play)
		press(AIRPLAY_BUTTON_PLAY);
	if (fail)
		source_fail("the MMI does not select it");
}

static void source_tick(uint64_t now)
{
	int late;

	pthread_mutex_lock(&g.src_lock);
	late = g.src_ask_ms && (int64_t)(now - g.src_ask_ms) > (g.src_loading ? SRC_LOAD_MS : SRC_WAIT_MS);
	pthread_mutex_unlock(&g.src_lock);
	if (late) {
		source_fail("the MMI did not start the player");
		hmi_say("SRC 0\n");
	}
	if (g.media_flow && (int64_t)(now - g.media_ms) > SILENT_MS) {
		g.media_flow = 0;
		player_playing(0);
		audio_end(AUDIO_MEDIA);
	}
}

static void media_am(const char *line)
{
	char ev[16];
	int conn = 0, play = 0;

	if (sscanf(line, "AM %15s %d", ev, &conn) != 2 || conn != MEDIA_CONN)
		return;
	pthread_mutex_lock(&g.src_lock);
	if (!strcmp(ev, "START")) {
		g.media_conn = 1;
		play = g.play_held && !g.media_flow;
		g.play_held = 0;
	} else if (!strcmp(ev, "STOP") || !strcmp(ev, "PAUSE") || !strcmp(ev, "ERROR")) {
		g.media_conn = 0;
	}
	pthread_mutex_unlock(&g.src_lock);
	if (play)
		press(AIRPLAY_BUTTON_PLAY);
}

static void media_read(void)
{
	int ask;

	pthread_mutex_lock(&g.src_lock);
	ask = g.play_held == 1;
	if (ask)
		g.play_held = 2;
	pthread_mutex_unlock(&g.src_lock);
	if (ask)
		hmi_say("PLAYS\n");
}

static void player_command(int cmd)
{
	int play = 0;

	switch (cmd) {
	case PLAYER_PLAY:
		pthread_mutex_lock(&g.src_lock);
		g.src_ask_ms = 0;
		if (!g.media_conn)
			g.play_held = 1;
		else
			play = !g.media_flow;
		pthread_mutex_unlock(&g.src_lock);
		if (play)
			press(AIRPLAY_BUTTON_PLAY);
		else if (player_reading())
			media_read();
		break;
	case PLAYER_PAUSE:
	case PLAYER_STOP:
	case PLAYER_CLOSED:
		pthread_mutex_lock(&g.src_lock);
		g.play_held = 0;
		pthread_mutex_unlock(&g.src_lock);
		press(AIRPLAY_BUTTON_PAUSE);
		break;
	case PLAYER_NEXT:
		press(AIRPLAY_BUTTON_NEXT);
		break;
	case PLAYER_PREV:
		press(AIRPLAY_BUTTON_PREVIOUS);
		break;
	}
}

static struct slot *slot_of(int type)
{
	int i = type - AIRPLAY_STREAM_MAIN_AUDIO;

	return i >= 0 && i < SLOTS ? &g.slot[i] : NULL;
}

static int is(const char *a, const char *b)
{
	return a && !strcmp(a, b);
}

static void on_audio_open(void *user, int type, const struct airplay_audio_format *fmt)
{
	struct slot *s = slot_of(type);
	const char *kind = fmt->audio_type;
	int media = type == AIRPLAY_STREAM_MAIN_HIGH_AUDIO ||
		    (type == AIRPLAY_STREAM_MAIN_AUDIO && (is(kind, "media") || is(kind, "compatibility")));

	(void)user;
	logmsg("audio: stream %d %s, %d Hz %d ch", type, kind ? kind : "?", fmt->sample_rate, fmt->channels);
	if (!s)
		return;
	s->to = TO_NONE;
	s->loud_ms = 0;
	s->held = is(kind, "telephony") || is(kind, "speechrecognition");
	if (fmt->codec != AIRPLAY_AUDIO_LPCM ||
	    pcm_in_open(&s->in, fmt->sample_rate, fmt->channels, media ? MEDIA_RATE : VOICE_RATE, media ? 2 : 1) < 0) {
		logmsg("audio: stream %d is in a format this unit does not play", type);
		return;
	}
	s->to = media ? TO_MEDIA : TO_VOICE;
	if (type == AIRPLAY_STREAM_MAIN_AUDIO)
		g.voice_open = !media;
}

static void media_packet(int loud, uint64_t now, const int16_t *pcm, size_t frames)
{
	if (loud)
		g.media_ms = now;
	if (!g.media_flow) {
		if (!loud)
			return;
		g.media_flow = 1;
		source_want();
		player_playing(1);
	}
	audio_put(AUDIO_MEDIA, (const uint8_t *)pcm, frames * 4);
}

static void on_audio_packet(void *user, int type, const uint8_t *p, size_t n, uint32_t rtp, uint16_t seq)
{
	struct slot *s = slot_of(type);
	uint64_t now = now_ms();
	size_t need, frames;
	int loud;

	(void)user;
	(void)rtp;
	(void)seq;
	if (!s || s->to == TO_NONE)
		return;
	need = pcm_in_max(&s->in, n) * s->in.out_channels;
	if (need > s->cap) {
		int16_t *b = realloc(s->buf, need * sizeof(*b));

		if (!b)
			return;
		s->buf = b;
		s->cap = need;
	}
	frames = pcm_in_run(&s->in, p, n, s->buf);
	loud = pcm_loud(p, n);
	if (loud)
		s->loud_ms = now;
	if (s->to == TO_MEDIA) {
		media_packet(loud, now, s->buf, frames);
		return;
	}
	if (!s->held && (!s->loud_ms || now - s->loud_ms > SILENT_MS))
		return;
	pthread_mutex_lock(&g.mix_lock);
	if (type == AIRPLAY_STREAM_ALT_AUDIO && g.voice_open && g.slot[S_MAIN].held) {
		voice_mix_put(&g.mix, s->buf, frames);
		frames = 0;
	} else {
		voice_mix_add(&g.mix, s->buf, frames);
	}
	pthread_mutex_unlock(&g.mix_lock);
	if (frames)
		audio_put(type == AIRPLAY_STREAM_ALT_AUDIO ? AUDIO_SYSTEM : AUDIO_SPEECH, (const uint8_t *)s->buf,
			  frames * 2);
}

static void on_audio_close(void *user, int type)
{
	struct slot *s = slot_of(type);

	(void)user;
	logmsg("audio: stream %d closed", type);
	if (!s)
		return;
	if (type == AIRPLAY_STREAM_MAIN_AUDIO)
		g.voice_open = 0;
	if (s->to == TO_VOICE)
		audio_end(type == AIRPLAY_STREAM_ALT_AUDIO ? AUDIO_SYSTEM : AUDIO_SPEECH);
	s->to = TO_NONE;
}

static void audio_state(int stream, int playing, int voice)
{
	logmsg("audio %d %s%s", stream, playing ? "playing" : "idle", voice ? " (voice)" : "");
	focus_active(voice && stream == AUDIO_SPEECH ? FOCUS_VOICE : stream, playing);
}

static void mic_cb(const uint8_t *pcm, size_t len, uint64_t ts)
{
	const int16_t *in = (const int16_t *)pcm;
	size_t frames = len / 2, at = 0, want;
	int rate = g.mic_rate;

	(void)ts;
	if (!rate)
		return;
	if (g.mic_rs.out_rate != rate) {
		resample_init(&g.mic_rs, VOICE_RATE, rate, 1);
		g.mic_n = 0;
	}
	want = (size_t)rate * MIC_MS / 1000;
	if (want > MIC_BYTES_MAX / 2)
		want = MIC_BYTES_MAX / 2;
	while (frames) {
		size_t n = frames > 128 ? 128 : frames;

		g.mic_n += resample_run(&g.mic_rs, in + at, n, g.mic_buf + g.mic_n);
		at += n;
		frames -= n;
		while (g.mic_n >= want) {
			pcm_to_be(g.mic_buf, want, g.mic_be);
			pthread_mutex_lock(&g.lock);
			if (g.airplay)
				airplay_mic_send(g.airplay, g.mic_be, want * 2, (int)want);
			pthread_mutex_unlock(&g.lock);
			g.mic_n -= want;
			memmove(g.mic_buf, g.mic_buf + want, g.mic_n * 2);
		}
	}
}

static void on_mic_open(void *user, const struct airplay_audio_format *fmt)
{
	(void)user;
	logmsg("mic: %s, %d Hz %d ch", fmt->audio_type ? fmt->audio_type : "?", fmt->sample_rate, fmt->channels);
	if (fmt->codec != AIRPLAY_AUDIO_LPCM || fmt->channels != 1)
		return;
	g.mic_rate = fmt->sample_rate;
	audio_voice(AUDIO_SPEECH, 1);
	focus_active(FOCUS_MIC, 1);
	audio_mic(1);
}

static void on_mic_close(void *user)
{
	(void)user;
	g.mic_rate = 0;
	audio_mic(0);
	focus_active(FOCUS_MIC, 0);
	audio_voice(AUDIO_SPEECH, 0);
}

static void on_iap_tunnel(void *user, struct cp_stream *stream)
{
	(void)user;
	stream->close(stream);
}

static void on_session_state(void *user, enum airplay_state state)
{
	static const char *const names[] = { "listening", "connected", "verified", "setup", "active", "disconnected" };

	(void)user;
	logmsg("airplay: %s", names[state]);
	g.state = state;
}

static void on_command(void *user, const char *type, const char *params)
{
	(void)user;
	(void)params;
	logmsg("phone: command %s", type);
	if (!strcmp(type, "requestUI"))
		hmi_say("HIDE\n");
}

static void on_phone_call(void *user, bool active)
{
	(void)user;
	if (active && !g.call && !g.shown)
		hmi_say("SHOW\n");
	g.call = active;
}

static void on_stage(void *user, enum iap2_link link, enum iap2_stage stage)
{
	(void)user;
	(void)link;
	logmsg("iap2: %s", iap2_stage_name(stage));
	if (stage == IAP2_STAGE_CARPLAY_START_SENT)
		g.start_sent = 1;
}

static void on_closed(void *user, enum iap2_link link, enum iap2_close_reason reason, const char *detail)
{
	(void)user;
	(void)link;
	logmsg("iap2: closed, %s (%s)", iap2_close_reason_name(reason), detail);
	g.link_closed = 1;
}

static void on_location_wanted(void *user, int wanted)
{
	(void)user;
	logmsg("location: %s", wanted ? "the phone asks for it" : "no longer wanted");
	g.location = wanted;
}

static void track_say(void)
{
	player_meta(g.np.title, g.np.artist, g.np.album, g.np.duration_ms / 1000);
}

static void position_say(void)
{
	player_position(iap2_now_playing_position(&g.np, (uint32_t)now_ms()) / 1000);
}

static void on_message(void *user, enum iap2_link link, uint16_t id, const uint8_t *body, size_t len)
{
	struct iap2_meta_report report;
	struct aa_nav nav;

	(void)user;
	(void)link;
	memset(&report, 0, sizeof(report));
	pthread_mutex_lock(&g.phone_lock);
	if (route_message(&g.route, id, body, len, &nav) && g.announced)
		nav_lines(&nav, hmi_send);
	if (id == 0x5001 && iap2_now_playing_merge(&g.np, body, len, (uint32_t)now_ms(), &report) == 1) {
		if (report.changed)
			track_say();
		position_say();
	}
	pthread_mutex_unlock(&g.phone_lock);
}

static void hmi_key(char type, int code, int a, int b)
{
	static uint64_t joy_ms;
	static int joy;
	int button = -1;
	const char *ui = NULL;

	if (type == 'T') {
		int n = b > 0 ? b : 1;

		pthread_mutex_lock(&g.lock);
		if (g.airplay)
			airplay_knob(g.airplay, a == 0 ? n : -n);
		pthread_mutex_unlock(&g.lock);
		return;
	}
	if (type == 'M') {
		int prev = joy;
		char c;

		joy = a;
		if (a < 1 || a > 8 || (a == 8 && prev) || now_ms() - joy_ms < JOY_MS)
			return;
		joy_ms = now_ms();
		c = JOY_MAP[a - 1];
		pthread_mutex_lock(&g.lock);
		if (g.airplay) {
			airplay_tilt(g.airplay, c == 'L' ? -TILT : c == 'R' ? TILT : 0,
				     c == 'U' ? -TILT : c == 'D' ? TILT : 0);
			airplay_tilt(g.airplay, 0, 0);
		}
		pthread_mutex_unlock(&g.lock);
		return;
	}
	if (type != 'P')
		return;
	switch (code) {
	case 17: button = AIRPLAY_BUTTON_SELECT; break;
	case 15: button = AIRPLAY_BUTTON_BACK; break;
	case 9: button = AIRPLAY_BUTTON_HOME; break;
	case 11:
	case 18:
	case 21: button = AIRPLAY_BUTTON_SIRI; break;
	case 16: button = AIRPLAY_BUTTON_PLAY_PAUSE; break;
	case 13: button = AIRPLAY_BUTTON_PREVIOUS; break;
	case 14: button = AIRPLAY_BUTTON_NEXT; break;
	case 5: ui = "maps:"; break;
	case 2: ui = "nowplaying:"; break;
	}
	if (button >= 0) {
		press(button);
	} else if (ui) {
		pthread_mutex_lock(&g.lock);
		if (g.airplay)
			airplay_request_ui(g.airplay, ui);
		pthread_mutex_unlock(&g.lock);
	}
}

static void hmi_line(char *line)
{
	if (line[0] == 'K' && line[1] == ' ' && strlen(line) > 4) {
		char *e;
		int code = strtol(line + 4, &e, 10), a = strtol(e, &e, 10), b = strtol(e, &e, 10);

		hmi_send(" ");
		hmi_key(line[2], code, a, b);
	} else if (!strcmp(line, "QUIT")) {
		logmsg("hmi > QUIT");
		kill(getpid(), SIGTERM);
	} else if (!strncmp(line, "CAR ", 4)) {
		pthread_mutex_lock(&g.car_lock);
		g.rhd = line[4] == '1';
		g.car_known = 1;
		pthread_cond_signal(&g.car_cond);
		pthread_mutex_unlock(&g.car_lock);
	} else if (!strncmp(line, "SHOWN ", 6)) {
		g.shown = atoi(line + 6) != 0;
		logmsg("display %s", g.shown ? "carplay" : "stock");
	} else if (!strncmp(line, "AM ", 3)) {
		logmsg("hmi > %s", line);
		media_am(line);
		focus_am(line);
	} else if (!strncmp(line, "SRC ", 4)) {
		logmsg("hmi > %s", line);
		source_answer(line + 4);
	} else if (!strncmp(line, "LIGHT ", 6)) {
		g.night = atoi(line + 6) != 0;
	}
}

static int hmi_connect(void)
{
	struct sockaddr_in a;
	int s = socket(AF_INET, SOCK_STREAM, 0), one = 1;

	memset(&a, 0, sizeof(a));
	a.sin_len = sizeof(a);
	a.sin_family = AF_INET;
	a.sin_port = htons(HMI_PORT);
	a.sin_addr.s_addr = inet_addr("127.0.0.1");
	if (s < 0 || connect(s, (struct sockaddr *)&a, sizeof(a)) < 0) {
		if (s >= 0)
			close(s);
		return -1;
	}
	setsockopt(s, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
	logmsg("connected to the HMI");
	pthread_mutex_lock(&g.hmi_lock);
	g.hmi_fd = s;
	pthread_mutex_unlock(&g.hmi_lock);
	hmi_say("PHONE CarPlay\n");
	return s;
}

static void *hmi_thread(void *arg)
{
	(void)arg;
	for (;;) {
		char line[600];
		int s = hmi_connect(), len = 0;

		if (s < 0) {
			delay(1000);
			continue;
		}
		if (g.announced)
			hmi_say("SESSION 1\n");
		if (g.announced && g.pictured)
			hmi_say("VIDEO 1\n");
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
					hmi_line(line);
				} else if (len < (int)sizeof(line) - 1) {
					line[len++] = in[i];
				}
		}
		logmsg("HMI disconnected");
		g.shown = 0;
		focus_hmi(0);
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = -1;
		pthread_mutex_unlock(&g.hmi_lock);
		close(s);
	}
	return NULL;
}

static void *gps_thread(void *arg)
{
	static uint8_t rec[4096];
	uint64_t sent = 0;
	struct gps gps;

	(void)arg;
	for (;;) {
		int fd = open(GPS_DEV, O_RDONLY);
		ssize_t n;

		if (fd < 0) {
			delay(GPS_RETRY_MS);
			continue;
		}
		memset(&gps, 0, sizeof(gps));
		while ((n = read(fd, rec, sizeof(rec))) > 0) {
			char text[2 * IAP2_NMEA_MAX];

			if (gps_record(&gps, rec, n) != 1 || !g.location || now_ms() - sent < GPS_SEND_MS ||
			    nmea_fix(&gps.loc, gps.num_sv, text, sizeof(text)) < 0)
				continue;
			sent = now_ms();
			pthread_mutex_lock(&g.lock);
			if (g.iap2)
				iap2_send_location(g.iap2, text);
			pthread_mutex_unlock(&g.lock);
		}
		close(fd);
		delay(GPS_RETRY_MS);
	}
	return NULL;
}

static void session_end_sound(void)
{
	int i;

	pthread_mutex_lock(&g.src_lock);
	g.src_ask_ms = 0;
	g.play_held = 0;
	g.media_flow = 0;
	pthread_mutex_unlock(&g.src_lock);
	player_session(0);
	avclock_active(0);
	focus_session(0);
	audio_voice(AUDIO_SPEECH, 0);
	audio_flush_all();
	for (i = 0; i < SLOTS; i++)
		g.slot[i].to = TO_NONE;
	memset(&g.mix, 0, sizeof(g.mix));
}

static void screen_left(void)
{
	uint64_t t = now_ms();

	if (!g.shown)
		return;
	while (g.shown && !g.closing && now_ms() - t < LEAVE_MS)
		delay(20);
	logmsg("display %s %lu ms after the session", g.shown ? "still carplay" : "left", (unsigned long)(now_ms() - t));
	if (!g.shown && !g.closing)
		delay(LEFT_MS);
}

static void leave(int code)
{
	static pthread_mutex_t once = PTHREAD_MUTEX_INITIALIZER;

	pthread_mutex_lock(&once);
	g.closing = 1;
	feedrm_close();
	if (g.announced)
		hmi_say("SESSION 0\n");
	player_session(0);
	graph_stop();
	feedrm_detach();
	player_detach();
	logmsg("cpd exit %d", code);
	_exit(code);
}

static void *signal_thread(void *arg)
{
	int sig = 0;

	while (sigwait(arg, &sig) != 0)
		;
	logmsg("signal %d, shutting down", sig);
	leave(0);
	return NULL;
}

struct screen {
	uint64_t hidden_ms;
	uint64_t idr_ms;
	uint64_t restart_ms;
	int taken;
	int night;
};

static void screen_tick(struct screen *s, struct airplay_server *airplay, uint64_t now)
{
	if (g.shown) {
		s->hidden_ms = 0;
		if (s->taken) {
			s->taken = 0;
			airplay_screen_return(airplay, 0);
			s->idr_ms = 0;
		}
	} else if (!s->hidden_ms) {
		s->hidden_ms = now;
	} else if (!s->taken && now - s->hidden_ms >= HIDE_MS && airplay_screen_active(airplay)) {
		if (airplay_take_screen(airplay, true, "Display hidden") == 0)
			s->taken = 1;
		else
			s->hidden_ms = now;
	}
	if (g.night >= 0 && g.night != s->night) {
		s->night = g.night;
		airplay_set_night_mode(airplay, s->night != 0);
	}
	if (g.shown && now - s->idr_ms > IOM_IDR_MS && !access(IOM_WANT_IDR, F_OK)) {
		unlink(IOM_WANT_IDR);
		s->idr_ms = now;
		airplay_force_key_frame(airplay);
	} else if (g.shown && now - s->idr_ms > IDR_MS && feedrm_want_idr()) {
		s->idr_ms = now;
		airplay_force_key_frame(airplay);
	}
	if (!g.pictured && !access(IOM_PICTURE, F_OK)) {
		g.pictured = 1;
		hmi_say("VIDEO 1\n");
	}
	if (feedrm_take_lost() && g.graph_asked && now - s->restart_ms > RESTART_MS) {
		s->restart_ms = now;
		logmsg("feed: io-media's reader closed, restarting the graph");
		graph_stop();
		feedrm_take_lost();
		graph_request();
	}
}

static void announce(void)
{
	struct aa_nav nav;

	pthread_mutex_lock(&g.phone_lock);
	g.announced = 1;
	player_session(1);
	if (g.media_flow)
		player_playing(1);
	if (g.np.valid) {
		track_say();
		position_say();
	}
	focus_session(1);
	avclock_active(1);
	hmi_say("SESSION 1\n");
	hmi_say("SHOW\n");
	if (route_guidance(&g.route, &nav))
		nav_lines(&nav, hmi_send);
	pthread_mutex_unlock(&g.phone_lock);
}

static void run(struct airplay_server *airplay)
{
	struct screen screen;
	uint64_t idle = now_ms();

	memset(&screen, 0, sizeof(screen));
	screen.night = -1;
	while (!g.closing && !g.link_closed) {
		uint64_t now;

		delay(TICK_MS);
		now = now_ms();
		if (g.state != AIRPLAY_STATE_ACTIVE) {
			if (!g.start_sent && !g.announced)
				idle = now;
			if (now - idle > CONNECT_MS) {
				logmsg("session: the phone did not connect to AirPlay in %d ms", CONNECT_MS);
				break;
			}
			continue;
		}
		idle = now;
		if (!g.announced)
			announce();
		screen_tick(&screen, airplay, now);
		source_tick(now);
		pthread_mutex_lock(&g.phone_lock);
		if (g.np.valid)
			position_say();
		pthread_mutex_unlock(&g.phone_lock);
	}
}

static int session(struct cp_mfi *mfi)
{
	static const struct airplay_callbacks acb = {
		.video_config = on_video_config,
		.video_frame = on_video_frame,
		.video_wanted = on_video_wanted,
		.audio_open = on_audio_open,
		.audio_packet = on_audio_packet,
		.audio_close = on_audio_close,
		.mic_open = on_mic_open,
		.mic_close = on_mic_close,
		.iap_tunnel = on_iap_tunnel,
		.session_state = on_session_state,
		.command = on_command,
		.phone_call = on_phone_call,
	};
	static const struct iap2_callbacks icb = {
		.on_stage = on_stage,
		.on_closed = on_closed,
		.on_message = on_message,
		.on_location_wanted = on_location_wanted,
	};
	struct airplay_config ac;
	struct iap2_wired_config wc;
	struct airplay_server *airplay;
	struct iap2_client *iap2;
	struct usb_iphone usb;
	int rc;

	g.link_closed = g.start_sent = g.location = g.call = g.pictured = g.graph_asked = 0;
	g.state = AIRPLAY_STATE_LISTENING;
	g.ts_first = 0;
	memset(&g.np, 0, sizeof(g.np));
	route_reset(&g.route);
	nav_reset();
	feedrm_reset();
	unlink(IOM_WANT_IDR);
	unlink(IOM_PICTURE);

	memset(&ac, 0, sizeof(ac));
	ac.name = "Audi MMI";
	ac.model = "MMI 3G";
	ac.manufacturer = "Audi";
	ac.storage_dir = CARPLAY_DIR;
	ac.width_px = WIDTH;
	ac.height_px = HEIGHT;
	ac.width_mm = WIDTH_MM;
	ac.height_mm = HEIGHT_MM;
	ac.max_fps = FPS;
	ac.automatic_look = true;
	ac.right_hand_drive = g.rhd;
	ac.knob_primary = true;
	ac.microphone = true;
	ac.entertainment_sample_rate = MEDIA_RATE;
	ac.mfi = mfi;
	ac.oem_icon_label = "Audi";
	memcpy(ac.oem_icons, icons, sizeof(icons));
	ac.oem_icon_count = sizeof(icons) / sizeof(icons[0]);
	airplay = airplay_start(&ac, &acb, NULL);
	if (!airplay)
		return -1;
	rc = usb_iphone_open(NULL, CARPLAY_DIR, OPEN_MS, &usb);
	if (rc < 0) {
		airplay_stop(airplay);
		return rc;
	}

	memset(&wc, 0, sizeof(wc));
	wc.name = ac.name;
	wc.model = ac.model;
	wc.manufacturer = ac.manufacturer;
	wc.serial = airplay_device_id(airplay);
	wc.firmware_version = "1.0";
	wc.hardware_version = "1.0";
	wc.usb_interface = 3;
	wc.available_current_ma = 500;
	wc.ip_addresses[0] = usb.address;
	wc.ip_address_count = 1;
	wc.airplay_port = airplay_port(airplay);
	wc.device_id = airplay_device_id(airplay);
	wc.public_key_hex = airplay_public_key_hex(airplay);
	wc.source_version = airplay_source_version(airplay);
	wc.location = 1;
	iap2 = iap2_wired_start(usb.carkit, &wc, mfi, &icb, NULL);
	if (iap2) {
		pthread_mutex_lock(&g.lock);
		g.airplay = airplay;
		g.iap2 = iap2;
		pthread_mutex_unlock(&g.lock);
		run(airplay);
		pthread_mutex_lock(&g.lock);
		g.airplay = NULL;
		g.iap2 = NULL;
		pthread_mutex_unlock(&g.lock);
		iap2_client_stop(iap2);
	}
	usb_iphone_close(&usb);
	airplay_stop(airplay);
	session_end_sound();
	if (g.announced) {
		g.announced = 0;
		hmi_say("SESSION 0\n");
		screen_left();
	}
	feedrm_stop();
	graph_stop();
	return iap2 ? 0 : -1;
}

static int wait_phone(int present, uint64_t limit, uint64_t steady)
{
	uint64_t t0 = now_ms(), since = t0;

	for (;;) {
		uint64_t now = now_ms();

		if (cp_usb_qnx_apple_present() != present)
			since = now;
		else if (now - since >= steady)
			return 1;
		if (limit && now - t0 >= limit)
			return 0;
		delay(TICK_MS);
	}
}

static void car_await(void)
{
	struct timespec t;
	int rc = 0;

	clock_gettime(CLOCK_MONOTONIC, &t);
	t.tv_sec += CAR_WAIT_MS / 1000;
	pthread_mutex_lock(&g.car_lock);
	while (!g.car_known && !rc)
		rc = pthread_cond_timedwait(&g.car_cond, &g.car_lock, &t);
	logmsg("car: driver on the %s%s", g.rhd ? "right" : "left", g.car_known ? "" : ", no coding from the HMI");
	pthread_mutex_unlock(&g.car_lock);
}

static void sound_start(void)
{
	struct focus_io fio = { hmi_say, logmsg };
	struct player_io pio = { player_command, logmsg, media_read };
	int conn[FOCUS_SLOTS], i;

	audio_defaults(&g.audio);
	audio_cfg_load(&g.audio, AUDIO_CFG_SAVED);
	audio_cfg_load(&g.audio, AUDIO_CFG);
	for (i = 0; i < AUDIO_STREAMS; i++)
		conn[i] = g.audio.out[i].conn;
	conn[FOCUS_MEDIA] = 0;
	conn[FOCUS_SYSTEM] = 0;
	conn[FOCUS_MIC] = g.audio.mic_conn;
	conn[FOCUS_VOICE] = g.audio.out[AUDIO_SPEECH].vconn;
	if (player_start(PLAYER_PATH, MEDIA_RATE, 2, &pio) < 0)
		logmsg("player %s failed", PLAYER_PATH);
	focus_init(conn, &fio);
	audio_start(&g.audio, audio_state, mic_cb);
}

int main(int argc, char **argv)
{
	static sigset_t sigs;
	pthread_condattr_t ca;
	struct cp_mfi *mfi;
	pthread_t t;

	g.hmi_fd = g.graph_fd = -1;
	g.night = -1;
	cp_log_sink = log_sink;
	if (argc == 3 && !strcmp(argv[1], "-t"))
		return !cp_mfi_local_load(argv[2]);
	signal(SIGPIPE, SIG_IGN);
	sigemptyset(&sigs);
	sigaddset(&sigs, SIGTERM);
	sigaddset(&sigs, SIGINT);
	sigaddset(&sigs, SIGHUP);
	pthread_sigmask(SIG_BLOCK, &sigs, NULL);
	pthread_mutex_init(&g.hmi_lock, NULL);
	pthread_mutex_init(&g.car_lock, NULL);
	pthread_mutex_init(&g.graph_lock, NULL);
	pthread_mutex_init(&g.mix_lock, NULL);
	pthread_mutex_init(&g.src_lock, NULL);
	pthread_mutex_init(&g.phone_lock, NULL);
	pthread_cond_init(&g.graph_cond, NULL);
	pthread_condattr_init(&ca);
	pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
	pthread_cond_init(&g.car_cond, &ca);
	pthread_create(&t, NULL, signal_thread, &sigs);

	logmsg("cpd starting");
	if (cp_usb_qnx_watch_start(NULL, NULL) < 0)
		leave(1);
	wait_phone(1, 0, 0);
	logmsg("an iPhone is connected");
	starter_await("START_RECLAIM", START_MS);
	mfi = cp_mfi_local_load(CARPLAY_DIR);
	if (!mfi) {
		logmsg("identity: the files in %s are not usable, waiting for the phone to be unplugged", CARPLAY_DIR);
		while (hmi_connect() < 0 && !wait_phone(0, 1000, 1000))
			;
		if (access(CARPLAY_DIR "/certificate.p7b", R_OK) || access(CARPLAY_DIR "/identity.pk8", R_OK))
			hmi_say("FAULT CarPlay identity files are missing|Install them with the CarPlay identity card\n");
		else
			hmi_say("FAULT CarPlay identity files are not valid|Install others with the CarPlay identity card\n");
		wait_phone(0, 0, GONE_MS);
		leave(1);
	}
	if (feedrm_start(FEED_PATH, FEED_SIZE, 1) < 0)
		logmsg("feed %s failed", FEED_PATH);
	feedrm_set_jump(150);
	if (avclock_start() < 0)
		logmsg("avclock: no DSP debug area (%s)", strerror(errno));
	sound_start();
	pthread_create(&t, NULL, graph_thread, NULL);
	pthread_create(&t, NULL, hmi_thread, NULL);
	pthread_create(&t, NULL, gps_thread, NULL);
	audio_prio();
	car_await();

	while (wait_phone(1, SETTLE_MS, 0)) {
		int rc = session(mfi);

		logmsg("session: ended (%d)", rc);
		if (g.closing)
			pause();
		if (rc == USB_IPHONE_ERR_DENIED)
			wait_phone(0, 0, GONE_MS);
		else
			wait_phone(0, rc < 0 ? RETRY_MS : GONE_MS, GONE_MS - 1000);
	}
	leave(0);
	return 0;
}
