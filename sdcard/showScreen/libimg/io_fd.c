#include <unistd.h>
#include "io.h"

__SRCVERSION("$IQ: io_fd.c,v 1.8 $");

static size_t io_fd_read(intptr_t fd, void *buf, size_t n);
static int io_fd_skip(intptr_t fd, size_t n);
static int io_fd_unread(intptr_t fd, const void *buf, size_t n);
static size_t io_fd_write(intptr_t fd, void *buf, size_t n);

int IO_FD(struct stream *s, va_list ap)
{
    int fd = va_arg(ap, int);

    if (s->mode & 1) {
        struct stream *r = s;

        if (lseek(fd, 0, SEEK_CUR) != -1) {
            s->unread = io_fd_unread;
            s->skip = io_fd_skip;
        }
        r->xfer = io_fd_read;
        r->handle = fd;
    } else {
        s->xfer = io_fd_write;
        s->handle = fd;
    }
    s->bufsize = 2048;
    return 0;
}

static size_t io_fd_read(intptr_t fd, void *buf, size_t n)
{
    int r = read(fd, buf, n);

    return r >= 0 ? r : 0;
}

static int io_fd_skip(intptr_t fd, size_t n)
{
    off_t r;

    if ((r = lseek(fd, n, SEEK_CUR)) != -1)
        r = 0;
    return r;
}

static int io_fd_unread(intptr_t fd, const void *buf, size_t n)
{
    off_t r;

    if ((r = lseek(fd, -n, SEEK_CUR)) != -1)
        r = 0;
    return r;
}

static size_t io_fd_write(intptr_t fd, void *buf, size_t n)
{
    int r = write(fd, buf, n);

    return r >= 0 ? r : 0;
}
