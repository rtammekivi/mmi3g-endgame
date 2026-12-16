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

#include "wavrm.h"
#include "wavbuf.h"

void logmsg(const char *fmt, ...);

#define TICK_MS 10
#define LOW_MS 120
#define SKIP_WAIT_MS 1500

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
	int flush;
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
	struct wav_ring r;
	unsigned hold_ms;
	unsigned lead_ms;
	uint64_t put_ms;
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
	int speed;
	uint64_t kept_ms;
	int closing;
	int rid;
	int ended;
	unsigned flow;
	uint64_t flow_wr;
	uint64_t skip_ms;
	uint64_t drop_until;
} w = { PTHREAD_MUTEX_INITIALIZER };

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
	return !w.speed && ms > w.kept_ms ? w.kept_ms : ms;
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

static int place(struct wav_ocb *o, uint64_t off, uint64_t ms, int64_t *floor, int *pad)
{
	int low = w.speed && level(o, off, ms) <= (int64_t)LOW_MS * (int64_t)w.bytes_ms;

	if ((o->skip == 1 && (o->sought || off != o->seq || (!o->flush && ms - w.skip_ms >= SKIP_WAIT_MS))) ||
	    (o->skip == 2 && off != o->seq)) {
		logmsg("wav %d: skip, %s at %llu after %u ms", o->id,
		       o->skip == 2 ? "reader sought again" : o->sought || off != o->seq ? "reader flushed" : "no flush seen",
		       (unsigned long long)off, (unsigned)(ms - w.skip_ms));
		o->hi = off;
		o->t0_ms = clock_ms(ms) - off / w.bytes_ms;
		o->sought = 0;
		o->flush = 0;
		anchor(o, off, ms);
		o->skip = 2;
	} else if (o->skip == 1) {
		if (!o->burst && !low)
			return 0;
		o->burst = 0;
		*floor = INT64_MAX;
		*pad = 0;
		return 1;
	} else if (o->skip == 2 && off >= WAV_HDR) {
		o->skip = 0;
	}
	if (!o->anchored || (o->flow != w.flow && !o->skip && o->base + data_off(off) >= (int64_t)w.flow_wr))
		anchor(o, off, ms);
	o->flow = w.flow;
	*floor = o->floor;
	*pad = low;
	return 1;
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
	uint64_t off = o->xtype ? o->xoff : (uint64_t)o->o.offset, waited;
	unsigned flags = 0;
	size_t len, z, n;
	int i, k, nseg, pad;
	int64_t floor;

	if (!place(o, off, ms, &floor, &pad))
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
	waited = ms > o->wait_ms ? ms - o->wait_ms : 0;
	if (waited > o->max_wait)
		o->max_wait = waited;
	if (flags & WAV_PAD)
		o->pads++;
	if (flags & WAV_JUMP)
		o->jumps++;
	if (flags & WAV_FAR)
		o->fars++;
	else if (off + len > o->hi)
		o->hi = off + len;
	if ((waited >= 500 || (flags & WAV_PAD)) && o->slow++ < 16)
		logmsg("wav %d: read %u at %llu want %u waited %u ms%s, lead %d ms", o->id, o->reads,
		       (unsigned long long)off, (unsigned)o->want, (unsigned)waited,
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

static void flush_turn(void)
{
	struct wav_ocb *o;

	for (o = w.ocbs; o; o = o->next)
		if (o->skip == 1 && o->flush)
			o->burst = 1;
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

static void (*read_cb)(void);

void wavrm_reader(void (*cb)(void))
{
	read_cb = cb;
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	if (!(o->o.ioflag & _IO_FLAG_RD))
		return EBADF;
	if (read_cb)
		read_cb();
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
	if (!o->started || (w.speed && level(o, 0, o->wait_ms) < 0)) {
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
		flush_turn();
		serve_all();
		pthread_mutex_unlock(&w.lock);
	}
	return NULL;
}

int wavrm_start(const char *path, int rate, int voices, unsigned hold_ms, unsigned lead_ms)
{
	resmgr_attr_t rattr;
	dispatch_context_t *ctp;
	pthread_t t;

	w.path = path;
	w.hold_ms = hold_ms;
	w.lead_ms = lead_ms < 400 ? 400 : lead_ms > 2000 ? 2000 : lead_ms;
	w.speed = 1000;
	w.bytes_ms = (size_t)rate * voices * 2 / 1000;
	w.r.cap = (size_t)rate * voices * 2 * 4;
	w.r.cap -= w.r.cap % 4;
	w.r.buf = malloc(w.r.cap);
	if (!w.r.buf)
		return -1;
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
	logmsg("wav: serving %s, %d Hz %d ch, read by the media player, hold %u ms, lead %u ms", path, rate, voices, hold_ms,
	       w.lead_ms);
	return 0;
}

void wavrm_put(const uint8_t *p, size_t n)
{
	uint64_t now = now_ms();

	pthread_mutex_lock(&w.lock);
	if (w.closing || (w.drop_until && now < w.drop_until)) {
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
	wav_ring_put(&w.r, p, n);
	w.put_ms = now;
	serve_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_end(void)
{
	pthread_mutex_lock(&w.lock);
	w.ended = 1;
	w.drop_until = 0;
	pthread_mutex_unlock(&w.lock);
}

void wavrm_close(void)
{
	if (!w.dpp)
		return;
	pthread_mutex_lock(&w.lock);
	w.closing = 1;
	release_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_clock(int running)
{
	struct wav_ocb *o;
	uint64_t now = now_ms();

	pthread_mutex_lock(&w.lock);
	if (!running != !w.speed) {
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
	if (!w.closing) {
		w.skip_ms = now_ms();
		w.drop_until = drop_ms ? w.skip_ms + drop_ms : 0;
		w.ended = 1;
		for (o = w.ocbs; o; o = o->next) {
			o->skip = 1;
			o->flush = 0;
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
			o->flush = 1;
	}
	flush_turn();
	serve_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_detach(void)
{
	if (w.dpp && w.rid != -1 && resmgr_detach(w.dpp, w.rid, _RESMGR_DETACH_PATHNAME) == -1)
		logmsg("wav: resmgr_detach %s: %s", w.path, strerror(errno));
}
