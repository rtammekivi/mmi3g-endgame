#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"

__SRCVERSION("$IQ: io.c,v 1.5 $");

static int io_stream_alloc_buf(struct stream *s)
{
    if (s->buf == NULL && (s->bufsize == 0 || (s->buf = malloc(s->bufsize)) == NULL))
        return -1;
    return 0;
}

static int io_stream_flush(struct stream *s)
{
    size_t n;

    if ((n = s->pos) != 0) {
        if (n > s->limit)
            n = s->limit;
        n = s->xfer(s->handle, s->buf, n);
        s->pos -= n;
        s->avail += n;
        s->offset += n;
        s->limit -= n;
        if (s->pos != 0) {
            if (n != 0)
                memmove(s->buf, s->buf + n, s->pos);
            return -1;
        }
    }
    return 0;
}

static size_t io_stream_read(void *ctx, void *buf, size_t n);
static int io_stream_skip(void *ctx, size_t n);
static int io_stream_unread(void *ctx, const void *buf, size_t n);
static size_t io_stream_write(void *ctx, const void *buf, size_t n);
static int io_stream_ctl(void *ctx, int cmd, void *arg);

io_stream_t *io_open(int (*fn)(struct stream *, va_list), enum io_mode mode, ...)
{
    struct stream *s;
    va_list ap;

    if (fn == NULL) {
        errno = EINVAL;
        return NULL;
    }
    switch (mode) {
    case IO_READ:
    case IO_WRITE:
        break;
    default:
        errno = EINVAL;
        return NULL;
    }
    if ((s = calloc(1, sizeof *s)) == NULL)
        return NULL;
    s->limit = -1;
    s->mode = mode;
    va_start(ap, mode);
    if (fn(s, ap) != 0) {
        free(s);
        return NULL;
    }
    va_end(ap);
    if (mode == 1) {
        io_stream_t *io = &s->io;

        io->ctx = s;
        io->read = io_stream_read;
        io->skip = io_stream_skip;
        io->unread = io_stream_unread;
        io->ctl = io_stream_ctl;
    } else {
        io_stream_t *io = &s->io;

        io->ctx = s;
        io->read = io_stream_write;
        io->ctl = io_stream_ctl;
    }
    return &s->io;
}

void io_close(io_stream_t *io)
{
    struct stream *s = io->ctx, *u = s;

    if (s->mode & 2)
        io_stream_flush(s);
    if (s->close != NULL)
        s->close(s);
    if (u->ubuf != NULL)
        free(u->ubuf);
    if (s->buf != NULL)
        free(s->buf);
}

static size_t io_stream_read(void *ctx, void *buf, size_t n)
{
    struct stream *s = ctx, *u = s;
    size_t total = 0, k;

    if (!(s->mode & 1)) {
        errno = EBADF;
        return 0;
    }
    if (u->ulen != 0) {
        total = u->ulen;
        if (total > n)
            total = n;
        memcpy(buf, u->ubuf, total);
        if ((u->ulen -= total) != 0)
            memmove(u->ubuf, u->ubuf + total, u->ulen);
        n -= total;
        buf = (char *)buf + total;
    }
    if (s->avail != 0) {
        k = n;
        if (k > s->avail)
            k = s->avail;
        total += k;
        n -= k;
        memcpy(buf, s->buf + s->pos, k);
        buf = (char *)buf + k;
        s->avail -= k;
        s->pos += k;
    }
    if (n != 0) {
        if (n < s->bufsize && io_stream_alloc_buf(s) == 0) {
            size_t want = s->bufsize;

            if (want > s->limit)
                want = s->limit;
            if ((s->avail = want) != 0) {
                s->avail = s->xfer(s->handle, s->buf, want);
                s->limit -= s->avail;
                s->offset += s->avail;
                if (n > s->avail)
                    n = s->avail;
                memcpy(buf, s->buf, n);
                s->pos = n;
                s->avail -= n;
                total += n;
            }
        } else {
            if (n > s->limit)
                n = s->limit;
            if (n != 0) {
                n = s->xfer(s->handle, buf, n);
                s->limit -= n;
                s->offset += n;
                total += n;
            }
        }
    }
    return total;
}

static int io_stream_skip(void *ctx, size_t n)
{
    struct stream *s = ctx, *u = s;
    size_t k, got;

    if (!(s->mode & 1)) {
        errno = EBADF;
        return -1;
    }
    if (n <= u->ulen) {
        if ((u->ulen -= n) != 0)
            memmove(u->ubuf, u->ubuf + n, u->ulen);
        return 0;
    }
    n -= u->ulen;
    if (n <= s->avail) {
        s->avail -= n;
        s->pos += n;
        u->ulen = 0;
        return 0;
    }
    n -= s->avail;
    if (n > s->limit)
        return -1;
    if (s->skip != NULL) {
        if ((got = s->skip(s->handle, n)) != 0)
            return -1;
        u->ulen = got;
        s->pos = s->bufsize;
        s->avail = got;
        s->limit -= n;
        s->offset += n;
        return 0;
    }
    if (io_stream_alloc_buf(s) != 0)
        return -1;
    s->avail = 0;
    u->ulen = 0;
    while (n > s->avail) {
        k = s->bufsize;
        if (k > s->limit)
            k = s->limit;
        if ((k = s->xfer(s->handle, s->buf, k)) == 0)
            return -1;
        s->limit -= k;
        s->offset += k;
        s->avail = k;
        n -= k;
    }
    if (n != 0) {
        s->pos = n;
        s->avail -= n;
    }
    return 0;
}

static int io_stream_unread(void *ctx, const void *buf, size_t n)
{
    struct stream *s = ctx, *u = s;
    size_t k;
    unsigned char *p;

    if (!(s->mode & 1)) {
        errno = EBADF;
        return -1;
    }
    if (s->pos >= n) {
        s->pos -= n;
        s->avail += n;
        return 0;
    }
    if (s->pos + n + s->avail > s->offset)
        return -1;
    if (s->unread != NULL) {
        int rc;

        if ((rc = s->unread(s->handle, buf, n + s->pos + s->avail)) != 0)
            return -1;
        s->avail = rc;
        s->pos = rc;
        s->offset -= n;
        s->limit += n;
        return 0;
    }
    k = n + u->ulen;
    if (k > u->usize) {
        if ((p = realloc(u->ubuf, k)) == NULL)
            return -1;
        u->ubuf = p;
        u->usize = k;
    }
    memcpy(u->ubuf + u->ulen, buf, n);
    u->ulen = k;
    s->avail += s->pos;
    s->pos = 0;
    return 0;
}

static size_t io_stream_write(void *ctx, const void *buf, size_t n)
{
    struct stream *s = ctx;
    size_t total = 0, k;

    if (!(s->mode & 2)) {
        errno = EBADF;
        return 0;
    }
    if (s->avail != 0) {
        k = n;
        if (k > s->avail)
            k = s->avail;
        total += k;
        n -= k;
        memcpy(s->buf + s->pos, buf, k);
        buf = (const char *)buf + k;
        s->avail -= k;
        s->pos += k;
    }
    if (n == 0 || io_stream_flush(s) != 0)
        return total;
    if (n < s->bufsize && io_stream_alloc_buf(s) == 0) {
        memcpy(s->buf, buf, n);
        s->avail = s->bufsize - n;
        s->pos += n;
    } else {
        if (n > s->limit)
            n = s->limit;
        n = s->xfer(s->handle, (void *)buf, n);
        s->limit -= n;
        s->offset += n;
    }
    return total + n;
}

static int io_stream_ctl(void *ctx, int cmd, void *arg)
{
    struct stream *s = ctx;
    size_t n;
    unsigned char *p;

    if (s->ctl == NULL || s->ctl(s->handle, cmd, arg) != 0) {
        switch (cmd) {
        case 1: {
            size_t *size = arg;

            n = *size;
            do {
                if (n == s->bufsize)
                    return 0;
            } while (0);
            *size = s->bufsize;
            if (s->buf != NULL) {
                if (n < s->pos && io_stream_flush(s) != 0)
                    return -1;
                if (n != 0) {
                    if ((p = realloc(s->buf, n)) == NULL)
                        return -1;
                    s->buf = p;
                } else {
                    free(s->buf);
                    s->buf = NULL;
                }
            }
            s->bufsize = n;
            break;
        }
        case 2:
            if (s->limit != (size_t)-1) {
                errno = EPERM;
                return -1;
            }
            s->limit = (size_t)arg;
            break;
        default:
            errno = EINVAL;
            return -1;
        }
    }
    return 0;
}
