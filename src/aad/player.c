#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/neutrino.h>
#include <sys/stat.h>

struct player_ocb;
#define IOFUNC_OCB_T struct player_ocb
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "player.h"

void logmsg(const char *fmt, ...);

#define TEXT 256
#define QUEUE 8
#define PCM_MS 3000
#define PCM_STAT_MS 5000

enum { EV_CONNECT = 1, EV_STATE = 2, EV_TRACK = 16, EV_POSITION = 32, EV_FLUSH = 256, EV_READ = 4 | 8 | 16 | 32 | 256 | 512 };
enum { ST_PLAYING = 1, ST_PAUSED = 2, ST_STOPPED = 3 };

struct player_ocb {
	iofunc_ocb_t o;
	int gen;
	int told;
	int player;
	int reads;
	int ended;
};

static struct {
	pthread_mutex_t lock;
	uint8_t *ring;
	size_t cap, rd, len, ms;
	int rcvid;
	size_t want;
	struct player_ocb *reader;
	unsigned long wait_ms, stat_ms, max_wait;
	unsigned long long put, got, lost;
	unsigned reads, overruns;
	int ended;
} d = { .lock = PTHREAD_MUTEX_INITIALIZER, .rcvid = -1 };

static struct {
	resmgr_connect_funcs_t cf;
	resmgr_io_funcs_t iof;
	iofunc_attr_t attr;
	iofunc_mount_t mount;
	iofunc_funcs_t funcs;
	iofunc_notify_t notify[3];
	dispatch_t *dpp;
	const char *path;
	int rid;
	int rate;
	struct player_io io;
	int on;
	int gen;
	int asked;
	unsigned long asked_ms;
	pthread_mutex_t alock;
	pthread_cond_t acond;
	unsigned mask;
	int state;
	int flow;
	int want;
	int position;
	int duration;
	int reports;
	char title[TEXT];
	char artist[TEXT];
	char album[TEXT];
	pthread_mutex_t qlock;
	pthread_cond_t qcond;
	int q[QUEUE];
	int qn;
} p = { .rid = -1, .state = ST_STOPPED, .qlock = PTHREAD_MUTEX_INITIALIZER, .qcond = PTHREAD_COND_INITIALIZER,
	.alock = PTHREAD_MUTEX_INITIALIZER };

static const char *const cmd_names[] = { "?", "play", "stop", "pause", "next", "previous", "closed" };

static void queue(int cmd)
{
	pthread_mutex_lock(&p.qlock);
	if (p.qn < QUEUE)
		p.q[p.qn++] = cmd;
	pthread_cond_signal(&p.qcond);
	pthread_mutex_unlock(&p.qlock);
}

static void *command_thread(void *arg)
{
	int cmd, i;

	(void)arg;
	for (;;) {
		pthread_mutex_lock(&p.qlock);
		while (!p.qn)
			pthread_cond_wait(&p.qcond, &p.qlock);
		cmd = p.q[0];
		p.qn--;
		for (i = 0; i < p.qn; i++)
			p.q[i] = p.q[i + 1];
		pthread_mutex_unlock(&p.qlock);
		logmsg("player: %s", cmd_names[cmd]);
		if (p.io.command)
			p.io.command(cmd);
	}
	return NULL;
}

static IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
	struct player_ocb *o = calloc(1, sizeof(*o));

	(void)ctp;
	(void)attr;
	if (o)
		o->gen = p.gen;
	return o;
}

static void ocb_free(IOFUNC_OCB_T *o)
{
	free(o);
}

static int live(const struct player_ocb *o)
{
	return p.on && o->gen == p.gen;
}

static unsigned long mono_ms(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return (unsigned long)t.tv_sec * 1000UL + t.tv_nsec / 1000000;
}

static void asked(resmgr_context_t *ctp)
{
	int first;

	pthread_mutex_lock(&p.alock);
	p.asked_ms = mono_ms();
	first = !p.asked;
	p.asked = 1;
	pthread_cond_broadcast(&p.acond);
	pthread_mutex_unlock(&p.alock);
	if (first)
		logmsg("player: pid %d asks for the player for the first time, session %d", (int)ctp->info.pid, p.on);
}

static void pcm_clear(const char *why);
static void pcm_set_ended(int ended);

static int do_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int r;

	asked(ctp);
	if (!p.on)
		return ENOENT;
	r = iofunc_open_default(ctp, msg, handle, extra);
	logmsg("player: opened by pid %d (%d)", (int)ctp->info.pid, r);
	return r;
}

static int do_stat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *o)
{
	asked(ctp);
	if (!live(o))
		return EBADF;
	return iofunc_stat_default(ctp, msg, &o->o);
}

static int do_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *o)
{
	int trig = 0;

	if (live(o) ? p.mask != 0 : !o->told)
		trig = _NOTIFY_COND_OBAND;
	return iofunc_notify(ctp, msg, p.notify, trig, NULL, NULL);
}

static int do_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o)
{
	union {
		int v[4];
		char s[TEXT];
	} out;
	const char *text = NULL;
	int nbytes = 0, ret = 0, cmd = 0, on = live(o);
	size_t n;

	memset(&out, 0, sizeof(out));
	switch (msg->i.dcmd) {
	case 0x50a:
	case 0x50d:
		cmd = PLAYER_PLAY;
		break;
	case 0x514:
		cmd = PLAYER_STOP;
		break;
	case 0x50c:
		cmd = PLAYER_PAUSE;
		break;
	case 0x50e:
		cmd = PLAYER_NEXT;
		break;
	case 0x50f:
		cmd = PLAYER_PREV;
		break;
	case 0x510:
	case 0x511:
		if (!on)
			return ENOSYS;
		break;
	case 0x4004051e:
		out.v[0] = on;
		if (on)
			p.mask &= ~EV_CONNECT;
		nbytes = 4;
		break;
	case 0x4004051f:
		out.v[0] = on ? p.state : ST_STOPPED;
		if (on)
			p.mask &= ~EV_STATE;
		nbytes = 4;
		break;
	case 0x400c0520:
		out.v[0] = on;
		out.v[1] = 0;
		out.v[2] = p.rate == 44100 ? 0 : p.rate == 48000 ? 1 : 2;
		nbytes = 12;
		break;
	case 0x400405c8:
		if (on) {
			out.v[0] = p.mask;
			p.mask &= ~EV_READ;
		} else {
			out.v[0] = o->told ? 0 : EV_CONNECT;
			o->told = 1;
		}
		nbytes = 4;
		break;
	case 0x40010564:
		text = p.title;
		break;
	case 0x40010565:
		text = p.artist;
		break;
	case 0x40010566:
		text = p.album;
		break;
	case 0x40010567:
		text = "";
		break;
	case 0x40040568:
	case 0x40040569:
		if (!on)
			return ENOSYS;
		nbytes = 4;
		break;
	case 0x4008056e:
		if (!on)
			return ENOSYS;
		out.v[0] = p.position;
		out.v[1] = p.duration;
		nbytes = 8;
		break;
	case 0x4010057c:
		if (!on)
			return ENOSYS;
		out.v[0] = p.position;
		out.v[1] = p.duration;
		out.v[2] = p.reports;
		out.v[3] = p.state == ST_PLAYING;
		nbytes = 16;
		break;
	case 0x4004057a:
	case 0x4004057b:
		nbytes = 4;
		break;
	case 0x5fc:
		pthread_mutex_lock(&d.lock);
		o->ended = 1;
		if (d.rcvid != -1 && d.reader == o) {
			MsgReply(d.rcvid, 0, NULL, 0);
			d.rcvid = -1;
		}
		pthread_mutex_unlock(&d.lock);
		break;
	case 0x5fd:
		pthread_mutex_lock(&d.lock);
		o->ended = 0;
		d.ended = 0;
		pthread_mutex_unlock(&d.lock);
		break;
	default:
		return ENOTTY;
	}
	if (cmd) {
		if (!on)
			return ENOSYS;
		o->player = 1;
		if (cmd == PLAYER_PLAY) {
			p.want = 1;
			p.state = p.flow ? ST_PLAYING : ST_PAUSED;
			pcm_set_ended(0);
		} else if (cmd == PLAYER_PAUSE && p.want) {
			p.want = 2;
		} else if (cmd == PLAYER_STOP) {
			p.want = 0;
			pcm_set_ended(1);
		}
		if (cmd == PLAYER_PAUSE || cmd == PLAYER_STOP)
			pcm_clear("the player stops");
		queue(cmd);
	}
	if (text) {
		if (!on)
			return ENOSYS;
		n = strlen(text) + 1;
		if (n > (size_t)msg->i.nbytes)
			n = msg->i.nbytes;
		if (n) {
			memcpy(out.s, text, n - 1);
			out.s[n - 1] = 0;
		}
		nbytes = n;
		if (n <= 1) {
			nbytes = 1;
			ret = 1;
		}
	}
	if (nbytes > (int)msg->i.nbytes)
		return EINVAL;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = nbytes;
	memcpy(_DEVCTL_DATA(msg->o), &out, nbytes);
	return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
}

static void pcm_clear(const char *why)
{
	pthread_mutex_lock(&d.lock);
	if (d.len)
		logmsg("pcm: %u ms not read dropped, %s", (unsigned)(d.len / d.ms), why);
	d.len = 0;
	d.rd = 0;
	pthread_mutex_unlock(&d.lock);
}

static void pcm_serve(unsigned long now)
{
	iov_t iov[2];
	size_t n = d.len < d.want ? d.len : d.want, first;
	unsigned long waited;
	int k = 1;

	if (d.rcvid == -1 || !n)
		return;
	first = d.cap - d.rd < n ? d.cap - d.rd : n;
	SETIOV(&iov[0], d.ring + d.rd, first);
	if (first < n) {
		SETIOV(&iov[1], d.ring, n - first);
		k = 2;
	}
	if (MsgReplyv(d.rcvid, n, iov, k) == -1)
		logmsg("pcm: read %u: reply of %u: %s", d.reads, (unsigned)n, strerror(errno));
	d.rcvid = -1;
	d.rd = (d.rd + n) % d.cap;
	d.len -= n;
	d.got += n;
	d.reads++;
	waited = now - d.wait_ms;
	if (waited > d.max_wait)
		d.max_wait = waited;
	if (now - d.stat_ms >= PCM_STAT_MS) {
		logmsg("pcm: %u reads, %llu bytes from the phone, %llu read, %u ms waiting, %u ms lost in %u overruns, "
		       "longest wait %lu ms",
		       d.reads, d.put, d.got, (unsigned)(d.len / d.ms), (unsigned)(d.lost / d.ms), d.overruns, d.max_wait);
		d.stat_ms = now;
		d.max_wait = 0;
	}
}

static void pcm_end(struct player_ocb *o, int error)
{
	pthread_mutex_lock(&d.lock);
	if (d.rcvid != -1 && (!o || d.reader == o)) {
		if (error)
			MsgError(d.rcvid, error);
		else
			MsgReply(d.rcvid, 0, NULL, 0);
		d.rcvid = -1;
	}
	pthread_mutex_unlock(&d.lock);
}

static void pcm_set_ended(int ended)
{
	pthread_mutex_lock(&d.lock);
	d.ended = ended;
	if (ended && d.rcvid != -1) {
		MsgReply(d.rcvid, 0, NULL, 0);
		d.rcvid = -1;
	}
	pthread_mutex_unlock(&d.lock);
}

void player_pcm(const uint8_t *pcm, size_t n)
{
	size_t wr, first;

	pthread_mutex_lock(&d.lock);
	if (!d.ring || !p.on || !p.want || n > d.cap) {
		pthread_mutex_unlock(&d.lock);
		return;
	}
	if (d.len + n > d.cap) {
		d.lost += d.len;
		d.overruns++;
		logmsg("pcm: nobody read for %u ms, dropped", (unsigned)(d.len / d.ms));
		d.len = 0;
		d.rd = 0;
	}
	wr = (d.rd + d.len) % d.cap;
	first = d.cap - wr < n ? d.cap - wr : n;
	memcpy(d.ring + wr, pcm, first);
	memcpy(d.ring, pcm + first, n - first);
	d.len += n;
	d.put += n;
	pcm_serve(mono_ms());
	pthread_mutex_unlock(&d.lock);
}

static int read_park(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	pthread_mutex_lock(&d.lock);
	if (!live(o) || !d.ring || !msg->i.nbytes || o->ended || d.ended) {
		pthread_mutex_unlock(&d.lock);
		MsgReply(ctp->rcvid, 0, NULL, 0);
		return _RESMGR_NOREPLY;
	}
	if (d.rcvid != -1) {
		pthread_mutex_unlock(&d.lock);
		return EBUSY;
	}
	d.wait_ms = mono_ms();
	if (!o->reads++) {
		logmsg("pcm: pid %d reads the phone's media audio, %u ms from before dropped", (int)ctp->info.pid,
		       (unsigned)(d.len / d.ms));
		d.len = 0;
		d.rd = 0;
		d.stat_ms = d.wait_ms;
		d.max_wait = 0;
	}
	d.rcvid = ctp->rcvid;
	d.want = msg->i.nbytes;
	d.reader = o;
	pcm_serve(d.wait_ms);
	pthread_mutex_unlock(&d.lock);
	return _RESMGR_NOREPLY;
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	int ret;

	if (!(o->o.ioflag & _IO_FLAG_RD))
		return EBADF;
	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return ENOSYS;
	ret = read_park(ctp, msg, o);
	if (p.io.reading)
		p.io.reading();
	return ret;
}

int player_reading(void)
{
	int r;

	pthread_mutex_lock(&d.lock);
	r = d.rcvid != -1;
	pthread_mutex_unlock(&d.lock);
	return r;
}

static int do_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o)
{
	int ours;

	pthread_mutex_lock(&d.lock);
	ours = d.rcvid != -1 && d.rcvid == ctp->rcvid;
	if (ours) {
		logmsg("pcm: read %u unblocked after %lu ms", d.reads, mono_ms() - d.wait_ms);
		MsgError(d.rcvid, EINTR);
		d.rcvid = -1;
	}
	pthread_mutex_unlock(&d.lock);
	return ours ? _RESMGR_NOREPLY : iofunc_unblock_default(ctp, msg, &o->o);
}

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	iofunc_notify_remove(ctp, p.notify);
	pcm_end(o, 0);
	if (o->reads)
		logmsg("pcm: reader closed after %d reads", o->reads);
	logmsg("player: closed by pid %d%s", (int)ctp->info.pid, o->player ? ", the player" : "");
	if (o->player && live(o) && p.want) {
		p.want = 0;
		queue(PLAYER_CLOSED);
	}
	return iofunc_close_ocb_default(ctp, reserved, &o->o);
}

static void *dispatch_thread(void *arg)
{
	dispatch_context_t *ctp = arg;

	for (;;) {
		if (!(ctp = dispatch_block(ctp)))
			break;
		dispatch_handler(ctp);
	}
	logmsg("player: dispatch_block: %s", strerror(errno));
	return NULL;
}

static void event(unsigned bits)
{
	p.mask |= bits;
	iofunc_notify_trigger(p.notify, 1, IOFUNC_NOTIFY_OBAND);
}

static void copy(char *dst, const char *src)
{
	snprintf(dst, TEXT, "%s", src ? src : "");
}

int player_start(const char *path, int rate, int voices, const struct player_io *io)
{
	resmgr_attr_t rattr;
	dispatch_context_t *ctp;
	pthread_condattr_t ca;
	pthread_t t;

	pthread_condattr_init(&ca);
	pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
	pthread_cond_init(&p.acond, &ca);
	p.path = path;
	p.rate = rate;
	p.io = *io;
	d.ms = (size_t)rate * voices * 2 / 1000;
	d.cap = d.ms * PCM_MS;
	d.ring = malloc(d.cap);
	if (!d.ring)
		return -1;
	IOFUNC_NOTIFY_INIT(p.notify);
	p.dpp = dispatch_create();
	if (!p.dpp)
		return -1;
	memset(&rattr, 0, sizeof(rattr));
	rattr.nparts_max = 1;
	rattr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &p.cf, _RESMGR_IO_NFUNCS, &p.iof);
	p.cf.open = do_open;
	p.iof.read = do_read;
	p.iof.unblock = do_unblock;
	p.iof.stat = do_stat;
	p.iof.notify = do_notify;
	p.iof.devctl = do_devctl;
	p.iof.close_ocb = do_close;
	p.funcs.nfuncs = _IOFUNC_NFUNCS;
	p.funcs.ocb_calloc = ocb_calloc;
	p.funcs.ocb_free = ocb_free;
	p.mount.funcs = &p.funcs;
	iofunc_attr_init(&p.attr, S_IFNAM | 0666, NULL, NULL);
	p.attr.mount = &p.mount;
	p.rid = resmgr_attach(p.dpp, &rattr, path, _FTYPE_ANY, 0, &p.cf, &p.iof, &p.attr);
	if (p.rid == -1) {
		logmsg("player: resmgr_attach %s: %s", path, strerror(errno));
		return -1;
	}
	ctp = dispatch_context_alloc(p.dpp);
	if (!ctp)
		return -1;
	pthread_create(&t, NULL, dispatch_thread, ctp);
	pthread_create(&t, NULL, command_thread, NULL);
	logmsg("player: serving %s, read for %d Hz %d ch PCM as the phone sends it", path, rate, voices);
	return 0;
}

void player_session(int on)
{
	if (!p.dpp)
		return;
	iofunc_attr_lock(&p.attr);
	if (on != p.on) {
		p.on = on;
		p.want = 0;
		p.flow = 0;
		p.state = ST_STOPPED;
		p.position = p.duration = 0;
		p.title[0] = p.artist[0] = p.album[0] = 0;
		p.mask = 0;
		if (!on) {
			p.gen++;
			iofunc_notify_trigger(p.notify, 1, IOFUNC_NOTIFY_OBAND);
		}
		logmsg("player: %s", on ? "available" : "gone");
	}
	iofunc_attr_unlock(&p.attr);
	if (!on) {
		pcm_end(NULL, 0);
		pcm_clear("the session ended");
	} else {
		pcm_set_ended(0);
	}
}

void player_playing(int on)
{
	int st = on ? ST_PLAYING : ST_PAUSED;

	if (!p.dpp)
		return;
	iofunc_attr_lock(&p.attr);
	p.flow = on;
	if (p.on && p.want == 2 && on && st != p.state) {
		logmsg("player: phone plays while MME holds the pause, state kept");
	} else if (p.on && p.want && st != p.state) {
		logmsg("player: phone %s", on ? "plays" : "paused");
		p.state = st;
		event(EV_STATE);
	}
	iofunc_attr_unlock(&p.attr);
}

void player_flush(void)
{
	if (!p.dpp)
		return;
	iofunc_attr_lock(&p.attr);
	if (p.on && p.want)
		event(EV_FLUSH);
	iofunc_attr_unlock(&p.attr);
}

void player_position(int seconds)
{
	if (!p.dpp)
		return;
	iofunc_attr_lock(&p.attr);
	if (p.on && seconds >= 0 && seconds * 1000 != p.position) {
		p.position = seconds * 1000;
		p.reports++;
		event(EV_POSITION);
	}
	iofunc_attr_unlock(&p.attr);
}

void player_meta(const char *title, const char *artist, const char *album, int seconds)
{
	if (!p.dpp)
		return;
	iofunc_attr_lock(&p.attr);
	if (p.on) {
		copy(p.title, title);
		copy(p.artist, artist);
		copy(p.album, album);
		p.duration = seconds > 0 ? seconds * 1000 : 0;
		p.position = 0;
		p.reports++;
		event(EV_TRACK | EV_POSITION);
	}
	iofunc_attr_unlock(&p.attr);
}

int player_wanted(void)
{
	return p.on ? p.want : 0;
}

long player_await(unsigned fresh_ms, unsigned limit_ms)
{
	unsigned long t0 = mono_ms();
	struct timespec t;

	if (!p.dpp)
		return 0;
	clock_gettime(CLOCK_MONOTONIC, &t);
	t.tv_sec += limit_ms / 1000;
	pthread_mutex_lock(&p.alock);
	while (!p.asked || mono_ms() - p.asked_ms >= fresh_ms) {
		if (pthread_cond_timedwait(&p.acond, &p.alock, &t)) {
			pthread_mutex_unlock(&p.alock);
			return -1;
		}
	}
	pthread_mutex_unlock(&p.alock);
	return (long)(mono_ms() - t0);
}

void player_detach(void)
{
	if (p.dpp && p.rid != -1 && resmgr_detach(p.dpp, p.rid, _RESMGR_DETACH_PATHNAME) == -1)
		logmsg("player: resmgr_detach %s: %s", p.path, strerror(errno));
}
