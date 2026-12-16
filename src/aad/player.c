#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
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

enum { EV_CONNECT = 1, EV_STATE = 2, EV_TRACK = 16, EV_POSITION = 32, EV_FLUSH = 256, EV_READ = 16 | 32 | 256 | 512 };
enum { ST_PLAYING = 1, ST_PAUSED = 2, ST_STOPPED = 3 };

struct player_ocb {
	iofunc_ocb_t o;
	int gen;
	int told;
	int player;
};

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
	char feed[80];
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
	char title[TEXT];
	char artist[TEXT];
	char album[TEXT];
	pthread_mutex_t qlock;
	pthread_cond_t qcond;
	int q[QUEUE];
	int qn;
} p = { .rid = -1, .state = ST_STOPPED, .qlock = PTHREAD_MUTEX_INITIALIZER, .qcond = PTHREAD_COND_INITIALIZER,
	.alock = PTHREAD_MUTEX_INITIALIZER };

static const char *const cmd_names[] = { "?", "play", "stop", "pause", "next", "previous", "closed", "clock stopped",
					  "clock running", "flushing", "flushed" };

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
		int v[3];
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
		p.mask &= ~EV_POSITION;
		out.v[0] = p.position;
		out.v[1] = p.duration;
		nbytes = 8;
		break;
	case 0x4004057a:
	case 0x4004057b:
		nbytes = 4;
		break;
	case PLAYER_DCMD_FEED:
		logmsg("player: pid %d asks for the feed, session %d", (int)ctp->info.pid, on);
		snprintf(out.s, sizeof(out.s), "%s", p.feed);
		nbytes = strlen(out.s) + 1;
		break;
	case PLAYER_DCMD_CLOCK:
		if (msg->i.nbytes < 4)
			return EINVAL;
		if (on) {
			int v = *(int *)_DEVCTL_DATA(msg->i);

			queue(v == 3 ? PLAYER_FLUSHING : v == 2 ? PLAYER_FLUSHED : v ? PLAYER_CLOCK_ON : PLAYER_CLOCK_OFF);
		}
		memset(&msg->o, 0, sizeof(msg->o));
		return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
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
		} else if (cmd == PLAYER_PAUSE && p.want) {
			p.want = 2;
		} else if (cmd == PLAYER_STOP) {
			p.want = 0;
		}
		queue(cmd);
	}
	if (text) {
		if (!on)
			return ENOSYS;
		p.mask &= ~EV_TRACK;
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

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	iofunc_notify_remove(ctp, p.notify);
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

int player_start(const char *path, const char *feed, int rate, const struct player_io *io)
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
	snprintf(p.feed, sizeof(p.feed), "%s", feed);
	IOFUNC_NOTIFY_INIT(p.notify);
	p.dpp = dispatch_create();
	if (!p.dpp)
		return -1;
	memset(&rattr, 0, sizeof(rattr));
	rattr.nparts_max = 1;
	rattr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &p.cf, _RESMGR_IO_NFUNCS, &p.iof);
	p.cf.open = do_open;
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
	logmsg("player: serving %s, feed %s at %d Hz", path, feed, rate);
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
