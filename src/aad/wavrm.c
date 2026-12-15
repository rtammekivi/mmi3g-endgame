#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/stat.h>

struct wav_ocb;
#define IOFUNC_OCB_T struct wav_ocb
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "iom.h"
#include "wavrm.h"
#include "wavbuf.h"
#include "focus.h"

void logmsg(const char *fmt, ...);

#define TICK_MS 10
#define LOW_MS 120
#define SKIP_WAIT_MS 1500
#define SKIP_BURST 3
#define STOP_FILE "/fs/tmpfs/aa_wavstop"

struct wav_ocb {
	iofunc_ocb_t o;
	struct wav_ocb *next;
	int id;
	int rcvid;
	int eof;
	size_t want;
	int64_t base;
	int started;
	int anchored;
	unsigned flow;
	int skip;
	int burst;
	int sought;
	uint64_t seq;
	int64_t floor;
	int64_t p0;
	uint64_t t0_ms;
	uint64_t hi;
	uint64_t stat_ms;
	uint64_t xoff;
	int xtype;
	uint64_t wait_ms;
	unsigned reads, pads, jumps, fars, seeks, slow;
	uint64_t max_wait;
	unsigned long long bytes, silence;
};

static struct {
	pthread_mutex_t lock;
	pthread_cond_t cond;
	struct wav_ring r;
	unsigned hold_ms;
	uint64_t put_ms;
	unsigned back_ms;
	size_t bytes_ms;
	struct wav_ocb *ocbs;
	int ids;
	resmgr_connect_funcs_t cf;
	resmgr_io_funcs_t iof;
	iofunc_attr_t attr;
	iofunc_mount_t mount;
	iofunc_funcs_t funcs;
	dispatch_t *dpp;
	const char *path;
	char url[80];
	const char *type;
	const char *output;
	int want_play;
	int fd;
	uint64_t read_ms;
	uint64_t play_ms;
	int retries;
	uint64_t start_wr;
	uint64_t pause_ms;
	int paused;
	int keep;
	int speed;
	int stop_mode;
	int stopping;
	uint64_t kept_ms;
	int busy;
	int closing;
	int rid;
	int native;
	uint64_t end_ms;
	unsigned lead_ms;
	int ended;
	unsigned flow;
	uint64_t flow_wr;
	uint64_t skip_ms;
	uint64_t drop_until;
} w = { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static uint64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
	struct wav_ocb *o = calloc(1, sizeof(*o));
	(void)ctp;
	(void)attr;
	if (!o)
		return NULL;
	o->rcvid = -1;
	pthread_mutex_lock(&w.lock);
	if (!w.native)
		o->base = wav_ring_base(&w.r, (size_t)(w.r.wr - w.start_wr));
	o->id = ++w.ids;
	o->next = w.ocbs;
	w.ocbs = o;
	pthread_mutex_unlock(&w.lock);
	return o;
}

static void ocb_free(IOFUNC_OCB_T *o)
{
	struct wav_ocb **pp;

	pthread_mutex_lock(&w.lock);
	for (pp = &w.ocbs; *pp; pp = &(*pp)->next) {
		if (*pp == o) {
			*pp = o->next;
			break;
		}
	}
	pthread_mutex_unlock(&w.lock);
	free(o);
}

static uint64_t clock_ms(uint64_t ms)
{
	return w.native && !w.speed && ms > w.kept_ms ? w.kept_ms : ms;
}

static int64_t level(struct wav_ocb *o, uint64_t end, uint64_t ms)
{
	return (int64_t)(end > o->hi ? end : o->hi) - (int64_t)((clock_ms(ms) - o->t0_ms) * w.bytes_ms);
}

static int64_t data_off(uint64_t off)
{
	return off < WAV_HDR ? 0 : (int64_t)(off - WAV_HDR);
}

static void anchor(struct wav_ocb *o, uint64_t off, uint64_t ms)
{
	int64_t lead = (int64_t)w.lead_ms * (int64_t)w.bytes_ms, have = level(o, off, ms);
	int flowing = !w.ended && ms - w.put_ms < w.hold_ms;

	if (have > 0)
		lead = have < lead ? lead - have : 0;
	o->p0 = (int64_t)w.r.wr - lead;
	o->p0 -= ((o->p0 % 4) + 4) % 4;
	o->floor = flowing ? (int64_t)w.flow_wr : (int64_t)w.r.wr;
	o->base = o->p0 - data_off(off);
	o->flow = w.flow;
	if (!o->anchored || o->p0 < o->floor)
		logmsg("wav %d: at %llu, %d ms behind live, %d ms of it silence%s", o->id, (unsigned long long)off,
		       (int)(((int64_t)w.r.wr - o->p0) / (int64_t)w.bytes_ms),
		       o->p0 < o->floor ? (int)((o->floor - o->p0) / (int64_t)w.bytes_ms) : 0, flowing ? ", phone playing" : "");
	o->anchored = 1;
}

static int native_map(struct wav_ocb *o, uint64_t off, uint64_t ms, int64_t *floor, int *pad)
{
	int low = w.speed && level(o, off, ms) <= (int64_t)LOW_MS * (int64_t)w.bytes_ms;

	if (o->skip == 1 && (o->sought || off != o->seq || ms - w.skip_ms >= SKIP_WAIT_MS)) {
		logmsg("wav %d: skip, %s at %llu after %u ms", o->id,
		       o->sought || off != o->seq ? "reader flushed" : "no flush seen", (unsigned long long)off,
		       (unsigned)(ms - w.skip_ms));
		o->hi = off;
		o->t0_ms = clock_ms(ms) - off / w.bytes_ms;
		o->sought = 0;
		anchor(o, off, ms);
		o->skip = 2;
	} else if (o->skip == 1) {
		if (!o->burst && !low)
			return 0;
		if (o->burst)
			o->burst--;
		*floor = INT64_MAX;
		*pad = 0;
		return 1;
	} else if (o->skip == 2) {
		if (off != o->seq)
			o->base = o->p0 - data_off(off);
		else if (off >= WAV_HDR)
			o->skip = 0;
	}
	if (!o->anchored || (o->flow != w.flow && !o->skip && o->base + data_off(off) >= (int64_t)w.flow_wr))
		anchor(o, off, ms);
	o->flow = w.flow;
	*floor = o->floor;
	*pad = low;
	return 1;
}

static int may_pad(struct wav_ocb *o, uint64_t off, uint64_t ms)
{
	int64_t back = (int64_t)w.back_ms * (int64_t)w.bytes_ms;

	if (w.keep || !w.speed)
		return 0;
	return level(o, off + o->want, ms) <= (ms - w.put_ms >= w.hold_ms ? back : back / 2);
}

static int add_iov(iov_t *iov, int k, const void *p, size_t n)
{
	SETIOV(&iov[k], p, n);
	return k + 1;
}

static void serve(struct wav_ocb *o, uint64_t ms)
{
	static uint8_t zero[65536];
	struct wav_seg seg[6];
	iov_t iov[16];
	uint64_t off = o->xtype ? o->xoff : (uint64_t)o->o.offset;
	unsigned flags = 0;
	size_t len, z, n;
	int i, k, nseg, pad;
	int64_t floor = INT64_MIN;

	if (!w.native)
		pad = may_pad(o, off, ms);
	else if (!native_map(o, off, ms, &floor, &pad))
		return;
	nseg = wav_map(&w.r, &o->base, off, o->want, pad, floor, seg, 6, &len, &flags);
	if (nseg == WAV_WAIT)
		return;
	for (i = k = 0; i < nseg; i++) {
		if (seg[i].p) {
			k = add_iov(iov, k, seg[i].p, seg[i].n);
			continue;
		}
		for (n = seg[i].n; n && k < (int)(sizeof(iov) / sizeof(iov[0])); n -= z) {
			z = n < sizeof(zero) ? n : sizeof(zero);
			k = add_iov(iov, k, zero, z);
		}
		len -= n;
		o->silence += seg[i].n - n;
	}
	if (ms - o->wait_ms > o->max_wait)
		o->max_wait = ms - o->wait_ms;
	if (flags & WAV_PAD)
		o->pads++;
	if (flags & WAV_JUMP)
		o->jumps++;
	if (flags & WAV_FAR)
		o->fars++;
	else if (off + len > o->hi)
		o->hi = off + len;
	if ((ms - o->wait_ms >= 500 || (flags & WAV_PAD)) && o->slow++ < 16)
		logmsg("wav %d: read %u at %llu want %u waited %u ms%s, lead %d ms", o->id, o->reads,
		       (unsigned long long)off, (unsigned)o->want, (unsigned)(ms - o->wait_ms),
		       flags & WAV_PAD ? ", padded" : "", (int)(level(o, 0, ms) / (int64_t)w.bytes_ms));
	if ((flags & (WAV_JUMP | WAV_FAR)) && o->jumps + o->fars <= 4)
		logmsg("wav %d: read %u at %llu want %u: %s%s", o->id, o->reads, (unsigned long long)off,
		       (unsigned)o->want, flags & WAV_JUMP ? "behind the ring, jumped" : "",
		       flags & WAV_FAR ? "beyond live, silence" : "");
	if (MsgReplyv(o->rcvid, len, iov, k) == -1)
		logmsg("wav %d: read %u at %llu: reply of %u in %d parts: %s", o->id, o->reads, (unsigned long long)off,
		       (unsigned)len, k, strerror(errno));
	if (!o->xtype)
		o->o.offset += len;
	o->seq = off + len;
	o->bytes += len;
	o->reads++;
	o->rcvid = -1;
	if (ms - o->stat_ms >= 5000) {
		o->stat_ms = ms;
		logmsg("wav %d: %u reads, %llu bytes, %u padded, %llu silence, lead %d ms, %d ms behind live, max wait %u ms",
		       o->id, o->reads, o->bytes, o->pads, o->silence, (int)(level(o, 0, ms) / (int64_t)w.bytes_ms),
		       (int)(((int64_t)w.r.wr - (o->base + (int64_t)off + (int64_t)len - WAV_HDR)) / (int64_t)w.bytes_ms),
		       (unsigned)o->max_wait);
	}
}

static void serve_all(void)
{
	struct wav_ocb *o;
	uint64_t ms = now_ms();

	for (o = w.ocbs; o; o = o->next)
		if (o->rcvid != -1)
			serve(o, ms);
}

static unsigned release_all(void)
{
	struct wav_ocb *o;
	unsigned n = 0;

	for (o = w.ocbs; o; o = o->next) {
		o->eof = 1;
		if (o->rcvid != -1) {
			MsgReply(o->rcvid, 0, NULL, 0);
			o->rcvid = -1;
			n++;
		}
	}
	return n;
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	if (!(o->o.ioflag & _IO_FLAG_RD))
		return EBADF;
	switch (msg->i.xtype & _IO_XTYPE_MASK) {
	case _IO_XTYPE_NONE:
		o->xtype = 0;
		break;
	case _IO_XTYPE_OFFSET:
		o->xtype = 1;
		o->xoff = ((struct _xtype_offset *)(&msg->i + 1))->offset;
		break;
	default:
		return ENOSYS;
	}
	pthread_mutex_lock(&w.lock);
	if (w.closing || o->eof) {
		pthread_mutex_unlock(&w.lock);
		MsgReply(ctp->rcvid, 0, NULL, 0);
		return _RESMGR_NOREPLY;
	}
	if (o->xtype && o->seeks++ < 8)
		logmsg("wav %d: pread at %llu", o->id, (unsigned long long)o->xoff);
	o->rcvid = ctp->rcvid;
	o->want = msg->i.nbytes;
	o->wait_ms = now_ms();
	w.read_ms = o->wait_ms;
	if (!o->started || (w.speed && !w.keep && level(o, 0, o->wait_ms) < 0)) {
		o->started = 1;
		o->stat_ms = o->wait_ms;
		o->t0_ms = clock_ms(o->wait_ms) - o->hi / w.bytes_ms;
	}
	if (!o->want) {
		MsgReply(o->rcvid, 0, NULL, 0);
		o->rcvid = -1;
	} else {
		serve(o, o->wait_ms);
	}
	pthread_mutex_unlock(&w.lock);
	return _RESMGR_NOREPLY;
}

static int do_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o)
{
	(void)msg;
	pthread_mutex_lock(&w.lock);
	if (o->rcvid != -1 && o->rcvid == ctp->rcvid) {
		logmsg("wav %d: read %u at %lld unblocked after %u ms", o->id, o->reads, (long long)o->o.offset,
		       (unsigned)(now_ms() - o->wait_ms));
		MsgError(o->rcvid, EINTR);
		o->rcvid = -1;
	}
	pthread_mutex_unlock(&w.lock);
	return _RESMGR_NOREPLY;
}

static int do_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *o)
{
	long long from = o->o.offset, by = (long long)msg->i.offset;
	int whence = msg->i.whence;
	int rc = iofunc_lseek_default(ctp, msg, &o->o);

	pthread_mutex_lock(&w.lock);
	if (o->skip == 1)
		o->sought = 1;
	if (o->seeks++ < 8)
		logmsg("wav %d: lseek %lld whence %d: %lld -> %lld (%d)", o->id, by, whence, from,
		       (long long)o->o.offset, rc);
	pthread_mutex_unlock(&w.lock);
	return rc;
}

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	pthread_mutex_lock(&w.lock);
	if (o->rcvid != -1) {
		logmsg("wav %d: close with read %u of %u at %lld pending for %u ms", o->id, o->reads, (unsigned)o->want,
		       (long long)o->o.offset, (unsigned)(now_ms() - o->wait_ms));
		MsgReply(o->rcvid, 0, NULL, 0);
		o->rcvid = -1;
	}
	logmsg("wav %d: close at %lld, %u reads, %llu bytes, %u padded reads, %llu bytes of silence, %u jumps, %u far, "
	       "max wait %u ms",
	       o->id, (long long)o->o.offset, o->reads, o->bytes, o->pads, o->silence, o->jumps, o->fars,
	       (unsigned)o->max_wait);
	pthread_mutex_unlock(&w.lock);
	return iofunc_close_ocb_default(ctp, reserved, &o->o);
}

static int do_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int rc = iofunc_open_default(ctp, msg, handle, extra);

	logmsg("wav: open pid %d -> %d (ocb %d)", ctp->info.pid, rc, rc == EOK ? w.ids : 0);
	return rc;
}

static void *dispatch_thread(void *arg)
{
	dispatch_context_t *ctp = arg;

	for (;;) {
		if (!(ctp = dispatch_block(ctp)))
			break;
		dispatch_handler(ctp);
	}
	logmsg("wav: dispatch_block: %s", strerror(errno));
	return NULL;
}

static void *tick_thread(void *arg)
{
	(void)arg;
	for (;;) {
		delay(TICK_MS);
		pthread_mutex_lock(&w.lock);
		serve_all();
		pthread_mutex_unlock(&w.lock);
	}
	return NULL;
}

static void hex(const char *label, const uint8_t *p, int n)
{
	char line[200];
	int i, len = 0;

	for (i = 0; i < n && len < (int)sizeof(line) - 10; i++)
		len += sprintf(line + len, "%s%02x", i % 4 ? "" : " ", p[i]);
	line[len] = 0;
	logmsg("wav: %s:%s", label, line);
}

static void log_error(int fd)
{
	static uint32_t buf[256];
	uint8_t er[IOM_ERROR_SIZE];
	int n, off;

	memset(er, 0, sizeof(er));
	if (iom_get(fd, IOM_DCMD_GET_ERROR, er, sizeof(er)) == 0)
		hex("error info", er, sizeof(er));
	else
		logmsg("wav: error info: %s", strerror(errno));
	while ((n = iom_read_events_nb(fd, buf, sizeof(buf))) > 7) {
		for (off = 0; off + 8 <= n;) {
			uint32_t *ev = (uint32_t *)((char *)buf + off);
			int len = ev[0] < 8 ? 8 : (int)ev[0];
			char label[32];

			if (off + len > n)
				len = n - off;
			snprintf(label, sizeof(label), "event %u", (unsigned)ev[1]);
			hex(label, (uint8_t *)(ev + 2), len - 8 > 48 ? 48 : len - 8);
			off += (len + 7) & ~7;
		}
	}
}

static int stop_mode(void)
{
	FILE *f = fopen(STOP_FILE, "r");
	int m = 1;

	if (f) {
		if (fscanf(f, "%d", &m) != 1 || m < 0 || m > 2)
			m = 1;
		fclose(f);
	}
	return m;
}

static int speed_due(void)
{
	return w.fd >= 0 && w.want_play && w.speed != (w.keep ? 0 : 1000);
}

static int set_speed(int fd, int speed)
{
	int rc = iom_set(fd, IOM_DCMD_SET_PLAY_SPEED, &speed, sizeof(speed));

	logmsg("wav: iom speed %d: %d %s", speed, rc, rc < 0 ? strerror(errno) : "");
	return rc;
}

static void change_speed(void)
{
	int speed = w.keep ? 0 : 1000, rc;
	struct wav_ocb *o;
	uint64_t now;

	w.busy = 1;
	pthread_mutex_unlock(&w.lock);
	rc = set_speed(w.fd, speed);
	pthread_mutex_lock(&w.lock);
	w.busy = 0;
	now = now_ms();
	if (rc < 0) {
		w.keep = 0;
		w.want_play = 0;
		w.paused = 1;
		w.pause_ms = now;
	} else if (!speed) {
		w.kept_ms = now;
		w.speed = 0;
	} else {
		for (o = w.ocbs; o; o = o->next) {
			o->t0_ms += now - w.kept_ms;
			o->wait_ms += now - w.kept_ms;
		}
		w.play_ms = now;
		w.read_ms = now;
		w.speed = speed;
	}
	pthread_cond_broadcast(&w.cond);
}

static void *graph_thread(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&w.lock);
	for (;;) {
		int want, fd, rc, pause_first = 0;

		while (w.want_play == (w.fd >= 0) && !speed_due()) {
			struct timespec ts;
			uint64_t now;

			clock_gettime(CLOCK_REALTIME, &ts);
			ts.tv_nsec += 500000000;
			if (ts.tv_nsec >= 1000000000) {
				ts.tv_sec++;
				ts.tv_nsec -= 1000000000;
			}
			pthread_cond_timedwait(&w.cond, &w.lock, &ts);
			if (!w.want_play)
				w.retries = 0;
			now = now_ms();
			if (w.want_play && w.fd >= 0 && w.speed && !w.keep && now - w.play_ms > 2000 &&
			    now - w.read_ms > 2000) {
				fd = w.fd;
				w.fd = -1;
				w.busy = 1;
				release_all();
				pthread_mutex_unlock(&w.lock);
				logmsg("wav: no read for %u ms, graph lost (retry %d)", (unsigned)(now - w.read_ms), w.retries + 1);
				log_error(fd);
				iom_stop(fd);
				close(fd);
				pthread_mutex_lock(&w.lock);
				w.busy = 0;
				pthread_cond_broadcast(&w.cond);
				if (++w.retries > 5) {
					logmsg("wav: giving up");
					w.want_play = 0;
				}
			}
		}
		if (speed_due()) {
			change_speed();
			continue;
		}
		want = w.want_play;
		fd = w.fd;
		if (want) {
			uint64_t t0 = now_ms();
			struct timespec ts;

			while (w.want_play && w.r.wr - w.start_wr < (uint64_t)w.back_ms * w.bytes_ms / 2 && now_ms() - t0 < 3000) {
				clock_gettime(CLOCK_REALTIME, &ts);
				ts.tv_nsec += 20000000;
				if (ts.tv_nsec >= 1000000000) {
					ts.tv_sec++;
					ts.tv_nsec -= 1000000000;
				}
				pthread_cond_timedwait(&w.cond, &w.lock, &ts);
			}
			if (!w.want_play)
				continue;
			logmsg("wav: %u ms buffered after %u ms", (unsigned)((w.r.wr - w.start_wr) / w.bytes_ms),
			       (unsigned)(now_ms() - t0));
		} else {
			pause_first = w.stop_mode == 2 && w.speed;
			w.stopping = 1;
			if (!pause_first && release_all())
				logmsg("wav: pending read ended");
		}
		w.busy = 1;
		pthread_mutex_unlock(&w.lock);
		if (want) {
			fd = iom_create_graph(w.type, "mmi3gaa_media", 0);
			logmsg("wav: iom create %s: %d %s", w.type, fd, fd < 0 ? strerror(errno) : "");
			if (fd >= 0) {
				rc = iom_attach_output(fd, w.output);
				logmsg("wav: iom output %s: %d %s", w.output, rc, rc < 0 ? strerror(errno) : "");
				rc = iom_attach_input(fd, w.url, 1);
				logmsg("wav: iom attach %s: %d %s", w.url, rc, rc < 0 ? strerror(errno) : "");
				for (rc = 0; rc < 60 && focus_state(FOCUS_MEDIA) < 2 && w.want_play; rc++)
					usleep(50000);
				logmsg("wav: media focus %d after %d ms", focus_state(FOCUS_MEDIA), rc * 50);
				rc = iom_play(fd);
				logmsg("wav: iom play: %d %s", rc, rc < 0 ? strerror(errno) : "");
				if (rc < 0)
					log_error(fd);
			}
			pthread_mutex_lock(&w.lock);
			w.busy = 0;
			pthread_cond_broadcast(&w.cond);
			if (fd < 0) {
				w.want_play = 0;
				continue;
			}
			w.fd = fd;
			w.speed = 1000;
			w.play_ms = now_ms();
			w.read_ms = w.play_ms;
		} else {
			if (pause_first) {
				set_speed(fd, 0);
				pthread_mutex_lock(&w.lock);
				release_all();
				pthread_mutex_unlock(&w.lock);
			}
			iom_stop(fd);
			close(fd);
			logmsg("wav: iom stopped");
			pthread_mutex_lock(&w.lock);
			w.busy = 0;
			w.fd = -1;
			w.stopping = 0;
			w.keep = 0;
			w.speed = 1000;
			pthread_cond_broadcast(&w.cond);
		}
	}
	return NULL;
}

int wavrm_start(const char *path, int rate, int voices, const char *type, const char *output, unsigned hold_ms, unsigned back_ms,
                unsigned lead_ms)
{
	resmgr_attr_t rattr;
	dispatch_context_t *ctp;
	pthread_t t;

	w.path = path;
	w.type = type;
	w.output = output;
	w.hold_ms = hold_ms;
	w.back_ms = back_ms < 800 ? 800 : back_ms;
	w.lead_ms = lead_ms < 400 ? 400 : lead_ms > 2000 ? 2000 : lead_ms;
	w.fd = -1;
	w.speed = 1000;
	w.stop_mode = 1;
	w.bytes_ms = (size_t)rate * voices * 2 / 1000;
	w.r.cap = (size_t)rate * voices * 2 * 4;
	w.r.cap -= w.r.cap % 4;
	w.r.buf = malloc(w.r.cap);
	if (!w.r.buf)
		return -1;
	snprintf(w.url, sizeof(w.url), "file:%s", path);
	wav_header(&w.r, rate, voices, WAVRM_SIZE);
	w.dpp = dispatch_create();
	if (!w.dpp)
		return -1;
	memset(&rattr, 0, sizeof(rattr));
	rattr.nparts_max = 4;
	rattr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &w.cf, _RESMGR_IO_NFUNCS, &w.iof);
	w.cf.open = do_open;
	w.iof.read = do_read;
	w.iof.unblock = do_unblock;
	w.iof.lseek = do_lseek;
	w.iof.close_ocb = do_close;
	w.funcs.nfuncs = _IOFUNC_NFUNCS;
	w.funcs.ocb_calloc = ocb_calloc;
	w.funcs.ocb_free = ocb_free;
	w.mount.funcs = &w.funcs;
	iofunc_attr_init(&w.attr, S_IFREG | 0444, NULL, NULL);
	w.attr.mount = &w.mount;
	w.attr.nbytes = WAVRM_SIZE;
	w.rid = resmgr_attach(w.dpp, &rattr, path, _FTYPE_ANY, 0, &w.cf, &w.iof, &w.attr);
	if (w.rid == -1) {
		logmsg("wav: resmgr_attach %s: %s", path, strerror(errno));
		return -1;
	}
	ctp = dispatch_context_alloc(w.dpp);
	if (!ctp)
		return -1;
	pthread_create(&t, NULL, dispatch_thread, ctp);
	pthread_create(&t, NULL, tick_thread, NULL);
	pthread_create(&t, NULL, graph_thread, NULL);
	logmsg("wav: serving %s, %d Hz %d ch, %s on %s, hold %u ms, back %u ms, lead %u ms", path, rate, voices, type, output,
	       hold_ms, back_ms, w.lead_ms);
	return 0;
}

void wavrm_put(const uint8_t *p, size_t n)
{
	pthread_mutex_lock(&w.lock);
	if (w.closing) {
		pthread_mutex_unlock(&w.lock);
		return;
	}
	if (w.native) {
		uint64_t now = now_ms();

		if (w.drop_until && now < w.drop_until) {
			pthread_mutex_unlock(&w.lock);
			return;
		}
		w.drop_until = 0;
		if (w.ended || now - w.put_ms >= w.hold_ms) {
			w.ended = 0;
			w.flow++;
			w.flow_wr = w.r.wr;
			logmsg("wav: phone audio %u starts", w.flow);
		}
	}
	if (w.paused && now_ms() - w.pause_ms < 300) {
		if (!w.keep) {
			pthread_mutex_unlock(&w.lock);
			return;
		}
	} else if (w.paused) {
		int kept = w.keep;

		w.paused = 0;
		w.keep = 0;
		if (!kept) {
			w.start_wr = w.r.wr;
			w.want_play = 1;
		}
		logmsg("wav: resume%s", kept ? ", graph kept" : "");
		pthread_cond_broadcast(&w.cond);
	}
	wav_ring_put(&w.r, p, n);
	w.put_ms = now_ms();
	pthread_cond_broadcast(&w.cond);
	serve_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_play(int on)
{
	if (w.native)
		return;
	pthread_mutex_lock(&w.lock);
	if (w.closing)
		on = 0;
	if (!on && w.keep && !w.closing) {
		pthread_mutex_unlock(&w.lock);
		return;
	}
	if (on && !w.want_play && w.fd < 0)
		w.start_wr = w.r.wr;
	if (!on) {
		w.paused = 0;
		w.keep = 0;
	}
	w.want_play = on;
	pthread_cond_broadcast(&w.cond);
	pthread_mutex_unlock(&w.lock);
}

void wavrm_pause(void)
{
	int mode = stop_mode(), held = focus_state(FOCUS_MEDIA) != 0;

	if (w.native) {
		pthread_mutex_lock(&w.lock);
		w.end_ms = now_ms();
		w.ended = 1;
		w.drop_until = 0;
		pthread_mutex_unlock(&w.lock);
		return;
	}
	pthread_mutex_lock(&w.lock);
	if (w.want_play && !w.paused) {
		w.paused = 1;
		w.pause_ms = now_ms();
		w.stop_mode = mode;
		if (mode == 1 && held && !w.stopping && (w.fd >= 0 || w.busy))
			w.keep = 1;
		else
			w.want_play = 0;
		logmsg("wav: pause, mode %d%s", mode, w.keep ? ", graph kept at speed 0" : "");
		pthread_cond_broadcast(&w.cond);
	}
	pthread_mutex_unlock(&w.lock);
}

void wavrm_drop(void)
{
	pthread_mutex_lock(&w.lock);
	if (w.keep) {
		w.keep = 0;
		w.want_play = 0;
		logmsg("wav: media connection gone, stopping the kept graph");
		pthread_cond_broadcast(&w.cond);
	}
	pthread_mutex_unlock(&w.lock);
}

void wavrm_close(void)
{
	uint64_t t0 = now_ms();

	if (!w.dpp)
		return;
	pthread_mutex_lock(&w.lock);
	w.closing = 1;
	w.want_play = 0;
	w.paused = 0;
	w.keep = 0;
	release_all();
	pthread_cond_broadcast(&w.cond);
	while ((w.fd >= 0 || w.busy) && now_ms() - t0 < 5000) {
		struct timespec ts;

		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_nsec += 100000000;
		if (ts.tv_nsec >= 1000000000) {
			ts.tv_sec++;
			ts.tv_nsec -= 1000000000;
		}
		pthread_cond_timedwait(&w.cond, &w.lock, &ts);
	}
	if (w.fd >= 0 || w.busy)
		logmsg("wav: graph still open after %u ms", (unsigned)(now_ms() - t0));
	pthread_mutex_unlock(&w.lock);
}

void wavrm_native(int on)
{
	w.native = on;
	logmsg("wav: %s", on ? "read by the media player, no graph of its own" : "own graph");
}

void wavrm_clock(int running)
{
	struct wav_ocb *o;
	uint64_t now = now_ms();

	pthread_mutex_lock(&w.lock);
	if (w.native && !running != !w.speed) {
		if (running) {
			for (o = w.ocbs; o; o = o->next) {
				o->t0_ms += now - w.kept_ms;
				o->wait_ms += now - w.kept_ms;
			}
			logmsg("wav: clock runs again after %u ms", (unsigned)(now - w.kept_ms));
		} else {
			w.kept_ms = now;
			logmsg("wav: clock stopped");
		}
		w.speed = running ? 1000 : 0;
	}
	pthread_mutex_unlock(&w.lock);
}

void wavrm_skip(unsigned drop_ms)
{
	struct wav_ocb *o;

	pthread_mutex_lock(&w.lock);
	if (w.native && !w.closing) {
		w.skip_ms = now_ms();
		w.drop_until = drop_ms ? w.skip_ms + drop_ms : 0;
		w.ended = 1;
		for (o = w.ocbs; o; o = o->next) {
			o->skip = 1;
			o->burst = 0;
			o->sought = 0;
		}
		logmsg("wav: skip, phone audio ignored for %u ms or until its stream restarts", drop_ms);
	}
	pthread_mutex_unlock(&w.lock);
}

void wavrm_flush(int done)
{
	struct wav_ocb *o;

	pthread_mutex_lock(&w.lock);
	for (o = w.ocbs; o; o = o->next) {
		if (o->skip != 1)
			continue;
		if (done)
			o->sought = 1;
		else
			o->burst = SKIP_BURST;
	}
	serve_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_detach(void)
{
	if (w.dpp && w.rid != -1 && resmgr_detach(w.dpp, w.rid, _RESMGR_DETACH_PATHNAME) == -1)
		logmsg("wav: resmgr_detach %s: %s", w.path, strerror(errno));
}
