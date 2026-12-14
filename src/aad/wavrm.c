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

void logmsg(const char *fmt, ...);

#define HDR 44
#define TICK_MS 10

struct wav_ocb {
	iofunc_ocb_t o;
	struct wav_ocb *next;
	int id;
	int rcvid;
	size_t want;
	uint64_t pos;
	unsigned hdr;
	uint64_t wait_ms;
	unsigned reads, pads;
	unsigned long long bytes, silence;
};

static struct {
	pthread_mutex_t lock;
	pthread_cond_t cond;
	uint8_t *ring;
	size_t cap;
	uint64_t wr;
	uint8_t hdr[HDR];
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
} w = { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static uint64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

static void header(int rate, int voices, uint32_t size)
{
	uint8_t *h = w.hdr;

	memcpy(h, "RIFF", 4);
	put32(h + 4, size - 8);
	memcpy(h + 8, "WAVEfmt ", 8);
	put32(h + 16, 16);
	h[20] = 1;
	h[21] = 0;
	h[22] = voices;
	h[23] = 0;
	put32(h + 24, rate);
	put32(h + 28, rate * voices * 2);
	h[32] = voices * 2;
	h[33] = 0;
	h[34] = 16;
	h[35] = 0;
	memcpy(h + 36, "data", 4);
	put32(h + 40, size - HDR);
}

static IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
	struct wav_ocb *o = calloc(1, sizeof(*o));
	uint64_t back;

	(void)ctp;
	(void)attr;
	if (!o)
		return NULL;
	o->rcvid = -1;
	pthread_mutex_lock(&w.lock);
	back = (uint64_t)w.back_ms * w.bytes_ms;
	o->pos = w.wr > back ? w.wr - back : 0;
	o->pos -= o->pos % 4;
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

static int held(struct wav_ocb *o, uint64_t ms)
{
	uint64_t since = w.put_ms > o->wait_ms ? w.put_ms : o->wait_ms;

	return ms - since < w.hold_ms;
}

static void serve(struct wav_ocb *o, uint64_t ms)
{
	iov_t iov[12];
	size_t avail, n = 0, take, off, first, pad, z;
	int k = 0;
	static uint8_t zero[16384];

	if (w.wr > o->pos + w.cap) {
		o->pos = w.wr - w.cap / 2;
		o->pos -= o->pos % 4;
	}
	avail = (size_t)(w.wr - o->pos);
	if (o->hdr < HDR) {
		if (avail + HDR - o->hdr < o->want && held(o, ms))
			return;
		n = HDR - o->hdr < o->want ? HDR - o->hdr : o->want;
		SETIOV(&iov[k++], w.hdr + o->hdr, n);
		o->hdr += n;
	} else if (avail < o->want && held(o, ms)) {
		return;
	}
	take = o->want - n < avail ? o->want - n : avail;
	off = (size_t)(o->pos % w.cap);
	first = w.cap - off < take ? w.cap - off : take;
	if (first)
		SETIOV(&iov[k++], w.ring + off, first);
	if (take > first)
		SETIOV(&iov[k++], w.ring, take - first);
	o->pos += take;
	n += take;
	pad = o->want - n;
	if (pad) {
		o->pads++;
		while (pad && k < (int)(sizeof(iov) / sizeof(iov[0]))) {
			z = pad < sizeof(zero) ? pad : sizeof(zero);
			SETIOV(&iov[k++], zero, z);
			n += z;
			pad -= z;
			o->silence += z;
		}
	}
	MsgReplyv(o->rcvid, n, iov, k);
	o->o.offset += n;
	o->bytes += n;
	o->reads++;
	o->rcvid = -1;
}

static void serve_all(void)
{
	struct wav_ocb *o;
	uint64_t ms = now_ms();

	for (o = w.ocbs; o; o = o->next)
		if (o->rcvid != -1)
			serve(o, ms);
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *o)
{
	if (!(o->o.ioflag & _IO_FLAG_RD))
		return EBADF;
	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return ENOSYS;
	pthread_mutex_lock(&w.lock);
	o->rcvid = ctp->rcvid;
	o->want = msg->i.nbytes;
	o->wait_ms = now_ms();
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
		MsgError(o->rcvid, EINTR);
		o->rcvid = -1;
	}
	pthread_mutex_unlock(&w.lock);
	return _RESMGR_NOREPLY;
}

static int do_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *o)
{
	int rc = iofunc_lseek_default(ctp, msg, &o->o);

	pthread_mutex_lock(&w.lock);
	if (rc == EOK) {
		if (o->o.offset < HDR)
			o->hdr = (unsigned)o->o.offset;
		else
			o->hdr = HDR;
	}
	if (o->reads < 4)
		logmsg("wav %d: lseek %lld whence %d -> %lld", o->id, (long long)msg->i.offset, msg->i.whence,
		       (long long)o->o.offset);
	pthread_mutex_unlock(&w.lock);
	return rc;
}

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *o)
{
	pthread_mutex_lock(&w.lock);
	if (o->rcvid != -1) {
		MsgReply(o->rcvid, 0, NULL, 0);
		o->rcvid = -1;
	}
	logmsg("wav %d: close, %u reads, %llu bytes, %u padded reads, %llu bytes of silence", o->id, o->reads, o->bytes,
	       o->pads, o->silence);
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

static void *graph_thread(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&w.lock);
	for (;;) {
		int want, fd, rc;

		while (w.want_play == (w.fd >= 0))
			pthread_cond_wait(&w.cond, &w.lock);
		want = w.want_play;
		fd = w.fd;
		pthread_mutex_unlock(&w.lock);
		if (want) {
			fd = iom_create_graph(w.type, "mmi3gaa_media", 0);
			logmsg("wav: iom create %s: %d %s", w.type, fd, fd < 0 ? strerror(errno) : "");
			if (fd >= 0) {
				rc = iom_attach_output(fd, w.output);
				logmsg("wav: iom output %s: %d %s", w.output, rc, rc < 0 ? strerror(errno) : "");
				rc = iom_attach_input(fd, w.url, 1);
				logmsg("wav: iom attach %s: %d %s", w.url, rc, rc < 0 ? strerror(errno) : "");
				rc = iom_play(fd);
				logmsg("wav: iom play: %d %s", rc, rc < 0 ? strerror(errno) : "");
				if (rc < 0)
					log_error(fd);
			}
			pthread_mutex_lock(&w.lock);
			if (fd < 0) {
				w.want_play = 0;
				continue;
			}
			w.fd = fd;
		} else {
			iom_stop(fd);
			close(fd);
			logmsg("wav: iom stopped");
			pthread_mutex_lock(&w.lock);
			w.fd = -1;
		}
	}
	return NULL;
}

int wavrm_start(const char *path, int rate, int voices, const char *type, const char *output, unsigned hold_ms)
{
	resmgr_attr_t rattr;
	dispatch_context_t *ctp;
	pthread_t t;

	w.path = path;
	w.type = type;
	w.output = output;
	w.hold_ms = hold_ms;
	w.back_ms = 200;
	w.fd = -1;
	w.bytes_ms = (size_t)rate * voices * 2 / 1000;
	w.cap = (size_t)rate * voices * 2 * 4;
	w.cap -= w.cap % 4;
	w.ring = malloc(w.cap);
	if (!w.ring)
		return -1;
	snprintf(w.url, sizeof(w.url), "file:%s", path);
	header(rate, voices, WAVRM_SIZE);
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
	if (resmgr_attach(w.dpp, &rattr, path, _FTYPE_ANY, 0, &w.cf, &w.iof, &w.attr) == -1) {
		logmsg("wav: resmgr_attach %s: %s", path, strerror(errno));
		return -1;
	}
	ctp = dispatch_context_alloc(w.dpp);
	if (!ctp)
		return -1;
	pthread_create(&t, NULL, dispatch_thread, ctp);
	pthread_create(&t, NULL, tick_thread, NULL);
	pthread_create(&t, NULL, graph_thread, NULL);
	logmsg("wav: serving %s, %d Hz %d ch, %s on %s, hold %u ms", path, rate, voices, type, output, hold_ms);
	return 0;
}

void wavrm_put(const uint8_t *p, size_t n)
{
	size_t off, first;

	pthread_mutex_lock(&w.lock);
	while (n) {
		off = (size_t)(w.wr % w.cap);
		first = w.cap - off < n ? w.cap - off : n;
		memcpy(w.ring + off, p, first);
		w.wr += first;
		p += first;
		n -= first;
	}
	w.put_ms = now_ms();
	serve_all();
	pthread_mutex_unlock(&w.lock);
}

void wavrm_play(int on)
{
	pthread_mutex_lock(&w.lock);
	w.want_play = on;
	pthread_cond_broadcast(&w.cond);
	pthread_mutex_unlock(&w.lock);
}
