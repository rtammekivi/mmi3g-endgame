#include <errno.h>
#include <stdlib.h>
#include <string.h>

struct ring {
	int						size;
	int						free;
	char					*start;
	char					*wpos;
	char					*rpos;
};

struct evhdr {
	unsigned short			alen;
	unsigned short			total;
	struct evhdr			*next;
};

struct evq {
	struct ring				ring;
	struct evhdr			*head;
	struct evhdr			*tail;
};

struct media_event {
	unsigned				type;
	unsigned				size;
};

static __attribute__((noinline)) void ring_release(struct ring *r, int n)
{
	r->free += n;
	r->rpos += n;
	if (r->rpos >= r->start + r->size)
		r->rpos -= r->size;
}

static __attribute__((noinline)) void ring_write(struct ring *r, char *pos, const char *src, int n)
{
	int chunk;

	while (n != 0) {
		chunk = r->start + r->size - pos;
		if (chunk > 0) {
			if (chunk > n)
				chunk = n;
			memcpy(pos, src, chunk);
			n -= chunk;
			pos += chunk;
			src += chunk;
		}
		pos -= r->size;
	}
}

static __attribute__((noinline)) void ring_read(struct ring *r, char *pos, char *dst, int n)
{
	int chunk;

	while (n != 0) {
		chunk = r->start + r->size - pos;
		if (chunk > 0) {
			if (chunk > n)
				chunk = n;
			memcpy(dst, pos, chunk);
			n -= chunk;
			pos += chunk;
			dst += chunk;
		}
		pos -= r->size;
	}
}

static __inline__ char *ring_alloc(struct ring *r, int n)
{
	char *p;

	if (r->size < n || r->free < n) {
		errno = ENOMEM;
		return 0;
	}
	r->free -= n;
	p = r->wpos;
	r->wpos += n;
	if (r->wpos >= r->start + r->size)
		r->wpos -= r->size;
	return p;
}

int media_event_init(struct evq **pq, void *buf, int len)
{
	struct evq *q;

	if (len == 0)
		return EINVAL;
	if (buf != 0 || (buf = malloc(len)) != 0) {
		q = buf;
		q->head = 0;
		q->tail = 0;
		q->ring.size = len - 32;
		q->ring.free = len - 32;
		q->ring.start = (char *)buf + 32;
		q->ring.wpos = (char *)buf + 32;
		q->ring.rpos = (char *)buf + 32;
		*pq = q;
		return 0;
	}
	return errno;
}

int media_event_add(struct ring *r, const struct media_event *ev, unsigned short len)
{
	struct evq *q = (struct evq *)r;
	struct evhdr hdr;
	char *p;
	struct media_event e;
	int need = ((len + 7) & ~7) + 8;

	if (r->size < need)
		return ENOMEM;
	while ((p = ring_alloc(r, need)) == 0) {
		ring_release(r, q->head->total);
		ring_read(r, (char *)&q->head->next, (char *)&q->head, 4);
	}
	hdr.total = need;
	need = (len + 7) & ~7;
	hdr.alen = need;
	hdr.next = 0;
	if (q->tail != 0)
		ring_write(r, (char *)&q->tail->next, (char *)&p, 4);
	if (q->head == 0)
		q->head = (struct evhdr *)p;
	q->tail = (struct evhdr *)p;
	ring_write(r, p, (char *)&hdr, 8);
	e.type = ev->type;
	e.size = need;
	ring_write(r, p + 8, (char *)&e, 8);
	ring_write(r, p + 16, (const char *)(ev + 1), len - 8);
	return 0;
}

int media_event_readbuf(struct ring *r, char *buf, int size)
{
	struct evq *q = (struct evq *)r;
	int total = 0;
	int n;

	while (q->head != 0 && q->head->total <= size) {
		n = q->head->total - 8;
		if ((unsigned)n > (unsigned)size)
			n = size;
		ring_read(r, (char *)q->head + 8, buf, n);
		buf += n;
		total += n;
		size -= n;
		if (q->head->alen <= n) {
			ring_release(r, q->head->total);
			ring_read(r, (char *)&q->head->next, (char *)&q->head, 4);
		}
	}
	return total;
}

int media_event_getnextlen(struct evq *q)
{
	if (q->head == 0)
		return 0;
	return q->head->total;
}
