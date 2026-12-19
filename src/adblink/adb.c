#include <errno.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "adb.h"

#define A_SYNC 0x434e5953
#define A_CNXN 0x4e584e43
#define A_OPEN 0x4e45504f
#define A_OKAY 0x59414b4f
#define A_CLSE 0x45534c43
#define A_WRTE 0x45545257
#define A_AUTH 0x48545541

#define A_VERSION 0x01000001
#define AUTH_TOKEN 1
#define AUTH_SIGNATURE 2
#define AUTH_RSAPUBLICKEY 3

#define CLOSE_GRACE 60
#define MIN_WINDOW 65536

struct pkt {
	struct pkt *next;
	size_t len, off;
	uint8_t data[1];
};

struct stream {
	struct stream *next;
	struct adb *a;
	uint32_t local, remote;
	int h;
	int rfd, wfd;
	int wake[2];
	int ready;
	int closed;
	int in_eof;
	int dead;
	int owe;
	int refs;
	struct pkt *inq, **intail;
	size_t inbytes;
	uint32_t bytes_in, bytes_out, pk_in, pk_out;
	struct timespec t0;
	char dest[64];
};

struct adb {
	struct adb_ops ops;
	pthread_mutex_t lock;
	pthread_cond_t cond;
	pthread_mutex_t tx;
	struct stream *streams;
	int threads;
	uint32_t next_id;
	uint32_t maxdata;
	uint32_t version;
	int online;
	int sig_done;
	const char *const *reverse;
	int nreverse;
	uint8_t hdr[ADB_HEADER];
	size_t hlen;
	uint8_t *payload;
	size_t plen, pwant;
};

static void logf_(struct adb *a, const char *fmt, ...)
{
	char msg[256];
	va_list ap;

	if (!a->ops.log)
		return;
	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	a->ops.log(a->ops.ctx, msg);
}

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

static uint32_t get32(const uint8_t *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static int send_msg(struct adb *a, uint32_t cmd, uint32_t arg0, uint32_t arg1, const void *data, size_t len)
{
	const uint8_t *d = data;
	uint8_t h[ADB_HEADER];
	uint32_t sum = 0;
	size_t i;
	int rc;

	if (a->version < A_VERSION)
		for (i = 0; i < len; i++)
			sum += d[i];
	put32(h, cmd);
	put32(h + 4, arg0);
	put32(h + 8, arg1);
	put32(h + 12, len);
	put32(h + 16, sum);
	put32(h + 20, cmd ^ 0xffffffff);
	pthread_mutex_lock(&a->tx);
	rc = a->ops.send(a->ops.ctx, h, sizeof(h));
	if (rc >= 0 && len)
		rc = a->ops.send(a->ops.ctx, data, len);
	pthread_mutex_unlock(&a->tx);
	return rc < 0 ? -1 : 0;
}

struct adb *adb_new(const struct adb_ops *ops, const char *const *reverse, int nreverse)
{
	struct adb *a = calloc(1, sizeof(*a));

	if (!a)
		return NULL;
	a->payload = malloc(ADB_MAXDATA);
	if (!a->payload) {
		free(a);
		return NULL;
	}
	a->ops = *ops;
	a->reverse = reverse;
	a->nreverse = nreverse;
	a->next_id = 1;
	a->maxdata = ADB_MAXDATA;
	if (!pthread_mutex_init(&a->lock, NULL)) {
		if (!pthread_cond_init(&a->cond, NULL)) {
			if (!pthread_mutex_init(&a->tx, NULL))
				return a;
			pthread_cond_destroy(&a->cond);
		}
		pthread_mutex_destroy(&a->lock);
	}
	free(a->payload);
	return NULL;
}

int adb_start(struct adb *a)
{
	static const char banner[] = "host::";

	logf_(a, "CNXN sent, waiting for the phone");
	return send_msg(a, A_CNXN, A_VERSION, ADB_MAXDATA, banner, sizeof(banner));
}

int adb_online(struct adb *a)
{
	return a->online;
}

size_t adb_want(struct adb *a)
{
	if (a->hlen < ADB_HEADER)
		return ADB_HEADER - a->hlen;
	return a->pwant - a->plen;
}

static size_t window(struct adb *a)
{
	return a->maxdata > MIN_WINDOW ? a->maxdata : MIN_WINDOW;
}

static void wake(struct stream *s)
{
	char c = 0;

	if (s->wake[1] >= 0)
		write(s->wake[1], &c, 1);
}

static struct stream *find_ref(struct adb *a, uint32_t local)
{
	struct stream *s;

	pthread_mutex_lock(&a->lock);
	for (s = a->streams; s; s = s->next)
		if (s->local == local)
			break;
	if (s)
		s->refs++;
	pthread_mutex_unlock(&a->lock);
	return s;
}

static void unref(struct stream *s)
{
	struct adb *a = s->a;

	pthread_mutex_lock(&a->lock);
	s->refs--;
	pthread_cond_broadcast(&a->cond);
	pthread_mutex_unlock(&a->lock);
}

static void unlink_locked(struct adb *a, struct stream *s)
{
	struct stream **pp;

	for (pp = &a->streams; *pp; pp = &(*pp)->next)
		if (*pp == s) {
			*pp = s->next;
			break;
		}
}

static struct stream *new_stream(struct adb *a, int h, uint32_t remote, const char *dest)
{
	struct stream *s = calloc(1, sizeof(*s));

	if (!s)
		return NULL;
	s->a = a;
	s->h = h;
	s->rfd = s->wfd = -1;
	s->wake[0] = s->wake[1] = -1;
	s->intail = &s->inq;
	s->remote = remote;
	strncpy(s->dest, dest, sizeof(s->dest) - 1);
	pthread_mutex_lock(&a->lock);
	s->local = a->next_id++;
	s->next = a->streams;
	a->streams = s;
	pthread_mutex_unlock(&a->lock);
	return s;
}

static void dequeue(struct stream *s, int all)
{
	struct adb *a = s->a;
	struct pkt *p;
	int okay = 0;

	pthread_mutex_lock(&a->lock);
	while ((p = s->inq)) {
		s->inq = p->next;
		if (!s->inq)
			s->intail = &s->inq;
		s->inbytes -= p->len;
		free(p);
		if (!all)
			break;
	}
	if (s->owe && s->inbytes <= window(a)) {
		s->owe = 0;
		okay = !s->closed;
	}
	pthread_mutex_unlock(&a->lock);
	if (okay)
		send_msg(a, A_OKAY, s->local, s->remote, NULL, 0);
}

static unsigned long elapsed_ms(const struct timespec *t0)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return (t.tv_sec - t0->tv_sec) * 1000 + (t.tv_nsec - t0->tv_nsec) / 1000000;
}

static void *pump(void *arg)
{
	struct stream *s = arg;
	struct adb *a = s->a;
	size_t cap = a->maxdata, fill = 0;
	uint8_t *out = malloc(cap);
	int rd_eof = 0, shut = 0, wr_err = 0, stop = !out, killed = 0;
	time_t deadline = 0;
	unsigned long ms;

	while (!stop) {
		fd_set rs, ws;
		struct timeval tv, *tvp = NULL;
		struct pkt *p;
		int n, maxfd, can_send, in_eof, closed;

		pthread_mutex_lock(&a->lock);
		stop = s->dead;
		in_eof = s->in_eof;
		closed = s->closed;
		can_send = s->ready && !closed;
		p = s->inq;
		pthread_mutex_unlock(&a->lock);
		if (stop)
			break;
		if (closed)
			fill = 0;
		if (wr_err && p) {
			dequeue(s, 1);
			continue;
		}
		if (can_send && fill) {
			size_t m = fill > a->maxdata ? a->maxdata : fill;

			if (a->ops.mps && m % a->ops.mps == 0)
				m--;
			pthread_mutex_lock(&a->lock);
			s->ready = 0;
			pthread_mutex_unlock(&a->lock);
			if (send_msg(a, A_WRTE, s->local, s->remote, out, m) < 0) {
				stop = 1;
				break;
			}
			s->bytes_out += m;
			s->pk_out++;
			fill -= m;
			memmove(out, out + m, fill);
			continue;
		}
		if (rd_eof && !fill) {
			if (closed)
				break;
			if (can_send) {
				pthread_mutex_lock(&a->lock);
				s->closed = 1;
				pthread_mutex_unlock(&a->lock);
				send_msg(a, A_CLSE, s->local, s->remote, NULL, 0);
				break;
			}
		}
		if (in_eof && !deadline)
			deadline = time(NULL) + CLOSE_GRACE;
		if (in_eof && !p && !shut) {
			a->ops.shut(a->ops.ctx, s->h);
			shut = 1;
		}
		FD_ZERO(&rs);
		FD_ZERO(&ws);
		FD_SET(s->wake[0], &rs);
		maxfd = s->wake[0];
		if (!rd_eof && (fill < cap || closed)) {
			FD_SET(s->rfd, &rs);
			if (s->rfd > maxfd)
				maxfd = s->rfd;
		}
		if (p && !shut) {
			FD_SET(s->wfd, &ws);
			if (s->wfd > maxfd)
				maxfd = s->wfd;
		}
		if (deadline) {
			long left = deadline - time(NULL);

			if (left <= 0) {
				killed = stop = 1;
				break;
			}
			tv.tv_sec = left;
			tv.tv_usec = 0;
			tvp = &tv;
		}
		n = select(maxfd + 1, &rs, &ws, NULL, tvp);
		if (n < 0) {
			if (errno == EINTR)
				continue;
			stop = 1;
			break;
		}
		if (FD_ISSET(s->wake[0], &rs)) {
			char b[64];

			while (read(s->wake[0], b, sizeof(b)) > 0)
				;
		}
		if (!rd_eof && FD_ISSET(s->rfd, &rs)) {
			n = read(s->rfd, closed ? out : out + fill, closed ? cap : cap - fill);
			if (n > 0) {
				if (!closed)
					fill += n;
			} else if (n == 0 || (errno != EAGAIN && errno != EINTR))
				rd_eof = 1;
		}
		if (p && !shut && FD_ISSET(s->wfd, &ws)) {
			n = write(s->wfd, p->data + p->off, p->len - p->off);
			if (n > 0)
				p->off += n;
			else if (n < 0 && errno != EAGAIN && errno != EINTR)
				wr_err = 1;
			if (wr_err)
				dequeue(s, 1);
			else if (p->off == p->len)
				dequeue(s, 0);
		}
	}
	if (stop)
		a->ops.stop(a->ops.ctx, s->h);
	pthread_mutex_lock(&a->lock);
	s->closed = 1;
	while (s->refs)
		pthread_cond_wait(&a->cond, &a->lock);
	unlink_locked(a, s);
	pthread_mutex_unlock(&a->lock);
	a->ops.reap(a->ops.ctx, s->h);
	ms = elapsed_ms(&s->t0);
	logf_(a, "stream %u (%s) closed%s: in %u B in %u WRTE, out %u B in %u WRTE, %lu.%03lu s, %lu KB/s", s->local,
	      s->dest, killed ? " (killed, no exit after CLSE)" : "", s->bytes_in, s->pk_in, s->bytes_out, s->pk_out,
	      ms / 1000, ms % 1000, ms ? (unsigned long)((s->bytes_in + s->bytes_out) / ms) * 1000 / 1024 : 0UL);
	dequeue(s, 1);
	close(s->wake[0]);
	close(s->wake[1]);
	free(out);
	free(s);
	pthread_mutex_lock(&a->lock);
	a->threads--;
	pthread_cond_broadcast(&a->cond);
	pthread_mutex_unlock(&a->lock);
	return NULL;
}

static void start_pump(struct adb *a, struct stream *s)
{
	pthread_attr_t attr;
	pthread_t t;
	int rc;

	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, 65536);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
	rc = pthread_create(&t, &attr, pump, s);
	pthread_attr_destroy(&attr);
	if (rc != 0) {
		logf_(a, "stream %u: no thread", s->local);
		pthread_mutex_lock(&a->lock);
		unlink_locked(a, s);
		a->threads--;
		pthread_mutex_unlock(&a->lock);
		send_msg(a, A_CLSE, s->local, s->remote, NULL, 0);
		a->ops.stop(a->ops.ctx, s->h);
		a->ops.reap(a->ops.ctx, s->h);
		close(s->wake[0]);
		close(s->wake[1]);
		free(s);
	}
}

static void open_reverses(struct adb *a)
{
	char cmd[96];
	int i;

	for (i = 0; i < a->nreverse; i++) {
		struct stream *s;

		snprintf(cmd, sizeof(cmd), "reverse:forward:%s;%s", a->reverse[i], a->reverse[i]);
		s = new_stream(a, -1, 0, cmd);
		if (!s)
			return;
		send_msg(a, A_OPEN, s->local, 0, cmd, strlen(cmd) + 1);
	}
}

static void on_open(struct adb *a, uint32_t remote, const uint8_t *data, size_t len)
{
	char dest[64];
	struct stream *s;
	int h, rfd = -1, wfd = -1, wk[2];

	if (len >= sizeof(dest))
		len = sizeof(dest) - 1;
	memcpy(dest, data, len);
	dest[len] = 0;
	if (pipe(wk) < 0) {
		logf_(a, "OPEN %s: no wake pipe: %s", dest, strerror(errno));
		send_msg(a, A_CLSE, 0, remote, NULL, 0);
		return;
	}
	own_fd(wk[0], 1);
	own_fd(wk[1], 1);
	h = a->ops.open(a->ops.ctx, dest, &rfd, &wfd);
	if (h < 0) {
		logf_(a, "OPEN %s refused", dest);
		close(wk[0]);
		close(wk[1]);
		send_msg(a, A_CLSE, 0, remote, NULL, 0);
		return;
	}
	s = new_stream(a, h, remote, dest);
	if (!s) {
		a->ops.reap(a->ops.ctx, h);
		close(wk[0]);
		close(wk[1]);
		send_msg(a, A_CLSE, 0, remote, NULL, 0);
		return;
	}
	s->rfd = rfd;
	s->wfd = wfd;
	s->wake[0] = wk[0];
	s->wake[1] = wk[1];
	s->ready = 1;
	clock_gettime(CLOCK_MONOTONIC, &s->t0);
	pthread_mutex_lock(&a->lock);
	a->threads++;
	pthread_mutex_unlock(&a->lock);
	logf_(a, "stream %u (%s) opened", s->local, dest);
	send_msg(a, A_OKAY, s->local, remote, NULL, 0);
	start_pump(a, s);
}

int adb_connect(struct adb *a, const char *dest, int h, int rfd, int wfd)
{
	struct stream *s;
	int wk[2];

	if (!a->online)
		return -1;
	if (pipe(wk) < 0) {
		logf_(a, "OPEN %s: no wake pipe: %s", dest, strerror(errno));
		return -1;
	}
	own_fd(wk[0], 1);
	own_fd(wk[1], 1);
	s = new_stream(a, h, 0, dest);
	if (!s) {
		close(wk[0]);
		close(wk[1]);
		return -1;
	}
	s->rfd = rfd;
	s->wfd = wfd;
	s->wake[0] = wk[0];
	s->wake[1] = wk[1];
	clock_gettime(CLOCK_MONOTONIC, &s->t0);
	pthread_mutex_lock(&a->lock);
	a->threads++;
	pthread_mutex_unlock(&a->lock);
	logf_(a, "stream %u (%s) opening", s->local, dest);
	send_msg(a, A_OPEN, s->local, 0, dest, strlen(dest) + 1);
	start_pump(a, s);
	return 0;
}

static void on_write(struct adb *a, uint32_t remote, uint32_t local, const uint8_t *data, size_t len)
{
	struct stream *s = find_ref(a, local);
	struct pkt *p;
	int okay = 0, fail = 0;

	if (!s)
		return;
	if (s->h < 0) {
		char msg[64];

		if (len >= sizeof(msg))
			len = sizeof(msg) - 1;
		memcpy(msg, data, len);
		msg[len] = 0;
		logf_(a, "%s: %s", s->dest, msg);
		send_msg(a, A_OKAY, local, remote, NULL, 0);
		unref(s);
		return;
	}
	p = malloc(sizeof(*p) + len);
	pthread_mutex_lock(&a->lock);
	if (s->closed) {
		free(p);
	} else if (!p) {
		s->closed = s->in_eof = 1;
		fail = 1;
	} else {
		p->next = NULL;
		p->len = len;
		p->off = 0;
		memcpy(p->data, data, len);
		*s->intail = p;
		s->intail = &p->next;
		s->inbytes += len;
		s->bytes_in += len;
		s->pk_in++;
		if (s->inbytes <= window(a))
			okay = 1;
		else
			s->owe = 1;
	}
	wake(s);
	pthread_mutex_unlock(&a->lock);
	if (okay)
		send_msg(a, A_OKAY, local, remote, NULL, 0);
	if (fail) {
		logf_(a, "stream %u: out of memory, closing", local);
		send_msg(a, A_CLSE, local, remote, NULL, 0);
	}
	unref(s);
}

static void on_close(struct adb *a, uint32_t local)
{
	struct stream *s;

	pthread_mutex_lock(&a->lock);
	for (s = a->streams; s; s = s->next)
		if (s->local == local)
			break;
	if (s && s->h < 0) {
		unlink_locked(a, s);
		free(s);
	} else if (s) {
		s->in_eof = 1;
		s->closed = 1;
		wake(s);
	}
	pthread_mutex_unlock(&a->lock);
}

static int handle(struct adb *a)
{
	uint32_t cmd = get32(a->hdr), arg0 = get32(a->hdr + 4), arg1 = get32(a->hdr + 8);
	const uint8_t *d = a->payload;
	size_t len = a->plen;

	switch (cmd) {
	case A_AUTH:
		if (arg0 != AUTH_TOKEN)
			break;
		if (!a->sig_done && a->ops.sign) {
			uint8_t sig[512];
			int n = a->ops.sign(a->ops.ctx, d, len, sig);

			if (n > 0) {
				logf_(a, "AUTH token, sending signature");
				return send_msg(a, A_AUTH, AUTH_SIGNATURE, 0, sig, n);
			}
			a->sig_done = 1;
		}
		if (!a->ops.pubkey)
			return -1;
		logf_(a, "AUTH token, sending public key: allow USB debugging on the phone");
		return send_msg(a, A_AUTH, AUTH_RSAPUBLICKEY, 0, a->ops.pubkey, strlen(a->ops.pubkey) + 1);
	case A_CNXN: {
		char banner[96];
		size_t n = len < sizeof(banner) - 1 ? len : sizeof(banner) - 1;

		memcpy(banner, d, n);
		banner[n] = 0;
		a->maxdata = arg1 < ADB_MAXDATA ? arg1 : ADB_MAXDATA;
		a->version = arg0 < A_VERSION ? arg0 : A_VERSION;
		logf_(a, "online: version %08x maxdata %u %s", arg0, a->maxdata, banner);
		if (!a->online) {
			a->online = 1;
			open_reverses(a);
		}
		break;
	}
	case A_OPEN:
		if (a->online)
			on_open(a, arg0, d, len);
		break;
	case A_OKAY: {
		struct stream *s = find_ref(a, arg1);

		if (!s)
			break;
		pthread_mutex_lock(&a->lock);
		s->remote = arg0;
		s->ready = 1;
		wake(s);
		pthread_mutex_unlock(&a->lock);
		unref(s);
		break;
	}
	case A_WRTE:
		on_write(a, arg0, arg1, d, len);
		break;
	case A_CLSE:
		on_close(a, arg1);
		break;
	case A_SYNC:
		break;
	default:
		logf_(a, "unknown command %08x", cmd);
		break;
	}
	return 0;
}

int adb_feed(struct adb *a, const uint8_t *p, size_t n)
{
	while (n) {
		size_t m;

		if (a->hlen < ADB_HEADER) {
			m = ADB_HEADER - a->hlen;
			if (m > n)
				m = n;
			memcpy(a->hdr + a->hlen, p, m);
			a->hlen += m;
			p += m;
			n -= m;
			if (a->hlen < ADB_HEADER)
				break;
			if ((get32(a->hdr) ^ get32(a->hdr + 20)) != 0xffffffff) {
				logf_(a, "bad magic");
				return -1;
			}
			a->pwant = get32(a->hdr + 12);
			a->plen = 0;
			if (a->pwant > ADB_MAXDATA) {
				logf_(a, "payload too large: %u", (unsigned)a->pwant);
				return -1;
			}
		} else {
			m = a->pwant - a->plen;
			if (m > n)
				m = n;
			memcpy(a->payload + a->plen, p, m);
			a->plen += m;
			p += m;
			n -= m;
		}
		if (a->hlen == ADB_HEADER && a->plen == a->pwant) {
			a->hlen = 0;
			if (handle(a) < 0)
				return -1;
		}
	}
	return 0;
}

void adb_disconnect(struct adb *a)
{
	struct stream *s;

	pthread_mutex_lock(&a->lock);
	a->online = 0;
	for (s = a->streams; s; s = s->next) {
		s->closed = 1;
		s->dead = 1;
		wake(s);
	}
	pthread_cond_broadcast(&a->cond);
	while (a->threads)
		pthread_cond_wait(&a->cond, &a->lock);
	while ((s = a->streams)) {
		a->streams = s->next;
		free(s);
	}
	pthread_mutex_unlock(&a->lock);
}

void adb_free(struct adb *a)
{
	if (!a)
		return;
	adb_disconnect(a);
	free(a->payload);
	if (pthread_mutex_destroy(&a->tx) | pthread_cond_destroy(&a->cond) | pthread_mutex_destroy(&a->lock))
		return;
	free(a);
}

int adb_service_parse(struct adb_service *s, const char *arg)
{
	char *e;

	s->port = strtol(arg, &e, 10);
	if (s->port <= 0 || s->port > 65535 || *e != '=')
		return -1;
	e++;
	if (!strcmp(e, "pty"))
		s->kind = ADB_SVC_PTY;
	else if (!strcmp(e, "sh"))
		s->kind = ADB_SVC_SH;
	else if (!strcmp(e, "xfer"))
		s->kind = ADB_SVC_XFER;
	else {
		s->kind = ADB_SVC_TCP;
		s->target = strtol(e, &e, 10);
		if (s->target <= 0 || s->target > 65535 || *e)
			return -1;
	}
	snprintf(s->spec, sizeof(s->spec), "tcp:%d", s->port);
	return 0;
}

const struct adb_service *adb_service_find(const struct adb_service *s, int n, const char *dest)
{
	int i;

	for (i = 0; i < n; i++)
		if (!strcmp(s[i].spec, dest))
			return &s[i];
	return NULL;
}
