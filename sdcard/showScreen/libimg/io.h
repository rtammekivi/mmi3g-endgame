#ifndef IO_H
#define IO_H

#include "img.h"

struct stream {
    intptr_t handle;
    int (*ctl)(intptr_t handle, int cmd, void *arg);
    size_t (*xfer)(intptr_t handle, void *buf, size_t n);
    int (*skip)(intptr_t handle, size_t n);
    int (*unread)(intptr_t handle, const void *buf, size_t n);
    unsigned mode;
    unsigned char *buf;
    size_t bufsize;
    size_t pos;
    size_t avail;
    size_t offset;
    size_t limit;
    void (*close)(struct stream *s);
    io_stream_t io;
    unsigned char *ubuf;
    size_t usize;
    size_t ulen;
};

#endif
