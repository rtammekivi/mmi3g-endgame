#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/stat.h>

struct feed_ocb;
#define IOFUNC_OCB_T struct feed_ocb
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "feed.h"
#include "feedrm.h"
#include "usb.h"

#ifndef ATTACH_FLAGS
#define ATTACH_FLAGS 0
#endif

#define LOG_OPS 16
#define LIVE_READS 64
#define DSP_AU_BYTES 48
#define PROBE_BYTES 262144

struct feed_ocb {
	iofunc_ocb_t o;
	struct feed_reader r;
	struct feed_ocb *next;
	int id;
	int rcvid;
	int eof;
	size_t want;
	unsigned reads;
	unsigned ops;
	unsigned long long bytes;
	uint64_t pos;
};

static struct {
	pthread_mutex_t lock;
	pthread_cond_t cond;
	uint64_t next_wake;
	struct feed f;
	struct feed_ocb *ocbs;
	int ids;
	resmgr_connect_funcs_t cf;
	resmgr_io_funcs_t iof;
	iofunc_attr_t attr;
	iofunc_mount_t mount;
	iofunc_funcs_t funcs;
	dispatch_t *dpp;
	const char *path;
	int rid;
	int lost;
	int closing;
	void (*wake)(void);
} rm;

static uint64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
	struct feed_ocb *o = calloc(1, sizeof(*o));

	(void)ctp;
	(void)attr;
	if (!o)
		return NULL;
	feed_reader_init(&o->r);
	o->rcvid = -1;
	pthread_mutex_lock(&rm.lock);
	o->id = ++rm.ids;
	o->next = rm.ocbs;
	rm.ocbs = o;
	pthread_mutex_unlock(&rm.lock);
	return o;
}

static void ocb_free(IOFUNC_OCB_T *o)
{
	struct feed_ocb **pp;

	pthread_mutex_lock(&rm.lock);
	for (pp = &rm.ocbs; *pp; pp = &(*pp)->next) {
		if (*pp == o) {
			*pp = o->next;
			break;
		}
	}
	pthread_mutex_unlock(&rm.lock);
	feed_reader_free(&o->r);
	free(o);
}

static int serve(struct feed_ocb *o, uint64_t ms)
{
	struct feed_iov fi[FEED_IOV];
	iov_t iov[FEED_IOV];
	struct feed_reader b = o->r;
	int had_idr = rm.f.want_idr;
	long n;
	int i, k;

	n = feed_read(&rm.f, &o->r, o->pos, o->want, ms, fi, &k);
	if (n == FEED_WAIT)
		return !had_idr && rm.f.want_idr;
	if (!o->reads || (size_t)n < o->want || b.resyncs != o->r.resyncs || b.overruns != o->r.overruns ||
	    b.jumps != o->r.jumps || b.switches != o->r.switches || b.fars != o->r.fars)
		logmsg("feed %d: read %u at %lld want %u -> %ld (sync %u overrun %u jump %u switch %u far %u pad %u)",
		       o->id, o->reads, (long long)o->pos, (unsigned)o->want, n, o->r.resyncs, o->r.overruns,
		       o->r.jumps, o->r.switches, o->r.fars, o->r.pads);
	for (i = 0; i < k; i++)
		SETIOV(&iov[i], fi[i].p, fi[i].n);
	MsgReplyv(o->rcvid, n, iov, k);
	o->pos += n;
	o->o.offset = o->pos < LONG_MAX ? (off_t)o->pos : LONG_MAX;
	o->bytes += n;
	o->reads++;
	o->rcvid = -1;
	if (o->bytes > PROBE_BYTES)
		rm.f.probe = 0;
	return !had_idr && rm.f.want_idr;
}

static unsigned release_all(void)
{
	struct feed_ocb *o;
	unsigned n = 0;

	for (o = rm.ocbs; o; o = o->next) {
		o->eof = 1;
		if (o->rcvid != -1) {
			MsgReply(o->rcvid, 0, NULL, 0);
			o->rcvid = -1;
			n++;
		}
	}
	return n;
}

static uint64_t next_due(void)
{
	struct feed_ocb *o;
	uint64_t due = 0;

	for (o = rm.ocbs; o; o = o->next)
		if (o->rcvid != -1 && o->r.due_ms && (!due || o->r.due_ms < due))
			due = o->r.due_ms;
	return due;
}

static void wake_tick(void)
{
	uint64_t due = next_due();

	if (due && (!rm.next_wake || due < rm.next_wake))
		pthread_cond_signal(&rm.cond);
}

static int serve_all(void)
{
	struct feed_ocb *o;
	uint64_t ms = now_ms();
	int woke = 0;

	for (o = rm.ocbs; o; o = o->next)
		if (o->rcvid != -1)
			woke |= serve(o, ms);
	return woke;
}

static int do_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int rc = iofunc_open_default(ctp, msg, handle, extra);

	logmsg("feed: open ioflag 0x%x pid %d -> %d (ocb %d)", msg->connect.ioflag, ctp->info.pid, rc,
	       rc == EOK ? rm.ids : 0);
	return rc;
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	int nonblock, woke;

	if (!(o->o.ioflag & _IO_FLAG_RD))
		return EBADF;
	nonblock = (o->o.ioflag & O_NONBLOCK) || (msg->i.xtype & _IO_XFLAG_NONBLOCK);
	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return ENOSYS;
	pthread_mutex_lock(&rm.lock);
	if (rm.closing || o->eof) {
		pthread_mutex_unlock(&rm.lock);
		MsgReply(ctp->rcvid, 0, NULL, 0);
		return _RESMGR_NOREPLY;
	}
	o->rcvid = ctp->rcvid;
	o->want = msg->i.nbytes;
	woke = serve(o, now_ms());
	if (o->rcvid != -1 && nonblock) {
		MsgError(o->rcvid, EAGAIN);
		o->rcvid = -1;
	} else if (o->rcvid != -1 && o->r.due_ms) {
		wake_tick();
	}
	pthread_mutex_unlock(&rm.lock);
	if (woke && rm.wake)
		rm.wake();
	return _RESMGR_NOREPLY;
}

static int do_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *o)
{
	(void)msg;
	pthread_mutex_lock(&rm.lock);
	if (o->rcvid != -1 && o->rcvid == ctp->rcvid) {
		logmsg("feed %d: read unblocked", o->id);
		MsgError(o->rcvid, EINTR);
		o->rcvid = -1;
	}
	pthread_mutex_unlock(&rm.lock);
	return _RESMGR_NOREPLY;
}

static int do_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *o)
{
	long long from = o->o.offset;
	int rc = iofunc_lseek_default(ctp, msg, &o->o);

	pthread_mutex_lock(&rm.lock);
	if (rc == EOK) {
		o->pos = o->o.offset;
		feed_reader_seek(&o->r, o->pos);
	}
	if (o->ops++ < LOG_OPS)
		logmsg("feed %d: lseek %lld whence %d: %lld -> %lld (%d)", o->id, (long long)msg->i.offset,
		       msg->i.whence, from, (long long)o->o.offset, rc);
	pthread_mutex_unlock(&rm.lock);
	return rc;
}

static int do_stat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *o)
{
	if (o->ops++ < LOG_OPS)
		logmsg("feed %d: stat", o->id);
	return iofunc_stat_default(ctp, msg, &o->o);
}

static int do_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *o)
{
	if (o->ops++ < LOG_OPS)
		logmsg("feed %d: devctl 0x%08x", o->id, msg->i.dcmd);
	return iofunc_devctl_default(ctp, msg, &o->o);
}

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	int lost = 0;

	pthread_mutex_lock(&rm.lock);
	if (o->rcvid != -1) {
		MsgReply(o->rcvid, 0, NULL, 0);
		o->rcvid = -1;
	}
	if (o->bytes >= PROBE_BYTES)
		rm.f.probe = 0;
	if (o->reads >= LIVE_READS && rm.f.active && !o->eof && !rm.closing) {
		rm.lost = 1;
		lost = 1;
	}
	logmsg("feed %d: close at %lld, %u reads, %llu bytes, sync %u overrun %u jump %u switch %u far %u pad %u",
	       o->id, (long long)o->pos, o->reads, o->bytes, o->r.resyncs, o->r.overruns, o->r.jumps,
	       o->r.switches, o->r.fars, o->r.pads);
	pthread_mutex_unlock(&rm.lock);
	if (lost && rm.wake)
		rm.wake();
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
	logmsg("feed: dispatch_block: %s", strerror(errno));
	return NULL;
}

static void *tick_thread(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&rm.lock);
	for (;;) {
		uint64_t due = next_due(), now;

		if (!due) {
			pthread_cond_wait(&rm.cond, &rm.lock);
			continue;
		}
		now = now_ms();
		if (due > now) {
			struct timespec ts;

			ts.tv_sec = (time_t)(due / 1000);
			ts.tv_nsec = (long)((due % 1000) * 1000000ULL);
			rm.next_wake = due;
			pthread_cond_timedwait(&rm.cond, &rm.lock, &ts);
			rm.next_wake = 0;
		}
		if (serve_all() && rm.wake) {
			pthread_mutex_unlock(&rm.lock);
			rm.wake();
			pthread_mutex_lock(&rm.lock);
		}
	}
	return NULL;
}

int feedrm_start(const char *path, long long size, unsigned pad_ms)
{
	resmgr_attr_t rattr;
	dispatch_context_t *ctp;
	pthread_condattr_t ca;
	pthread_t t;

	pthread_mutex_init(&rm.lock, NULL);
	pthread_condattr_init(&ca);
	pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
	pthread_cond_init(&rm.cond, &ca);
	pthread_condattr_destroy(&ca);
	if (feed_init(&rm.f, FEED_RING) < 0)
		return -1;
	rm.f.pad_ms = pad_ms;
	rm.path = path;
	rm.dpp = dispatch_create();
	if (!rm.dpp)
		return -1;
	memset(&rattr, 0, sizeof(rattr));
	rattr.nparts_max = FEED_IOV;
	rattr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &rm.cf, _RESMGR_IO_NFUNCS, &rm.iof);
	rm.cf.open = do_open;
	rm.iof.read = do_read;
	rm.iof.unblock = do_unblock;
	rm.iof.lseek = do_lseek;
	rm.iof.stat = do_stat;
	rm.iof.devctl = do_devctl;
	rm.iof.close_ocb = do_close;
	rm.funcs.nfuncs = _IOFUNC_NFUNCS;
	rm.funcs.ocb_calloc = ocb_calloc;
	rm.funcs.ocb_free = ocb_free;
	rm.mount.funcs = &rm.funcs;
	iofunc_attr_init(&rm.attr, S_IFREG | 0444, NULL, NULL);
	rm.attr.mount = &rm.mount;
	rm.attr.nbytes = size;
	rm.rid = resmgr_attach(rm.dpp, &rattr, path, _FTYPE_ANY, ATTACH_FLAGS, &rm.cf, &rm.iof, &rm.attr);
	if (rm.rid == -1) {
		logmsg("feed: resmgr_attach %s: %s", path, strerror(errno));
		return -1;
	}
	ctp = dispatch_context_alloc(rm.dpp);
	if (!ctp)
		return -1;
	pthread_create(&t, NULL, dispatch_thread, ctp);
	pthread_create(&t, NULL, tick_thread, NULL);
	logmsg("feed: serving %s, size %lld, ring %d, pad %u ms", path, size, FEED_RING, pad_ms);
	return 0;
}

void feedrm_put(const uint8_t *p, size_t n)
{
	pthread_mutex_lock(&rm.lock);
	feed_put(&rm.f, p, n, now_ms());
	serve_all();
	wake_tick();
	pthread_mutex_unlock(&rm.lock);
}

void feedrm_reset(void)
{
	pthread_mutex_lock(&rm.lock);
	feed_reset(&rm.f);
	rm.lost = 0;
	pthread_mutex_unlock(&rm.lock);
}

void feedrm_probe(void)
{
	pthread_mutex_lock(&rm.lock);
	rm.f.probe = 1;
	pthread_mutex_unlock(&rm.lock);
}

void feedrm_stop(void)
{
	pthread_mutex_lock(&rm.lock);
	feed_stop(&rm.f);
	serve_all();
	pthread_mutex_unlock(&rm.lock);
}

int feedrm_ready(void)
{
	int v;

	pthread_mutex_lock(&rm.lock);
	v = feed_ready(&rm.f);
	pthread_mutex_unlock(&rm.lock);
	return v;
}

unsigned feedrm_lag(void)
{
	struct feed_ocb *o, *best = NULL;
	unsigned v = 0;

	pthread_mutex_lock(&rm.lock);
	for (o = rm.ocbs; o; o = o->next)
		if (o->reads && (!best || o->reads > best->reads))
			best = o;
	if (best)
		v = feed_reader_lag(&rm.f, &best->r, best->pos, now_ms());
	pthread_mutex_unlock(&rm.lock);
	return v;
}

unsigned feedrm_undecoded(unsigned behind, unsigned *unread, unsigned *age_ms)
{
	struct feed_ocb *o, *best = NULL;
	unsigned v = 0;

	*unread = *age_ms = 0;
	pthread_mutex_lock(&rm.lock);
	for (o = rm.ocbs; o; o = o->next)
		if (o->reads && (!best || o->reads > best->reads))
			best = o;
	if (best)
		v = feed_undecoded(&rm.f, &best->r, best->pos, now_ms(), behind, DSP_AU_BYTES, unread, age_ms);
	pthread_mutex_unlock(&rm.lock);
	return v;
}

void feedrm_set_jump(unsigned ms)
{
	pthread_mutex_lock(&rm.lock);
	rm.f.lag_ms = ms;
	pthread_mutex_unlock(&rm.lock);
}

void feedrm_set_wake(void (*fn)(void))
{
	rm.wake = fn;
}

int feedrm_take_lost(void)
{
	int v;

	pthread_mutex_lock(&rm.lock);
	v = rm.lost;
	rm.lost = 0;
	pthread_mutex_unlock(&rm.lock);
	return v;
}

int feedrm_want_idr(void)
{
	int v;

	pthread_mutex_lock(&rm.lock);
	v = feed_take_want_idr(&rm.f);
	pthread_mutex_unlock(&rm.lock);
	return v;
}

void feedrm_release(void)
{
	unsigned n;

	if (!rm.dpp)
		return;
	pthread_mutex_lock(&rm.lock);
	n = release_all();
	pthread_mutex_unlock(&rm.lock);
	if (n)
		logmsg("feed: %u pending reads ended", n);
}

void feedrm_close(void)
{
	if (!rm.dpp)
		return;
	pthread_mutex_lock(&rm.lock);
	rm.closing = 1;
	feed_stop(&rm.f);
	release_all();
	pthread_mutex_unlock(&rm.lock);
}

void feedrm_detach(void)
{
	if (rm.dpp && rm.rid != -1 && resmgr_detach(rm.dpp, rm.rid, _RESMGR_DETACH_PATHNAME) == -1)
		logmsg("feed: resmgr_detach %s: %s", rm.path, strerror(errno));
}
