/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "graph.h"

#define DCMD_IOM_QUERY 0xc0300f12

void *malloc(unsigned size);
void *realloc(void *p, unsigned size);

typedef struct {
    long long id;
    unsigned size;
    unsigned short mask;
    unsigned short strmask;
    unsigned short sizes[16];
} iom_query_t;

iom_buffer_t *iom_graph_query(int fd, const char *name, iom_buffer_t *result) __asm__("FUN_089f66e0");

static const struct iom_query_field {
    unsigned char offset;
    unsigned char size;
    unsigned short bit;
} iom_query_fields[] = {
    { 8, 88, 0 },
    { 12, 64, 1 },
    { 16, 48, 2 },
};

iom_buffer_t *iom_graph_query(int fd, const char *name, iom_buffer_t *result)
{
    iom_buffer_t *buf;
    iom_query_t req;
    iom_query_t reply;
    iov_t siov[2];
    iov_t riov[2];
    const struct iom_query_field *f;
    int i;
    char *p, *s, **strings, *data, **field;
    unsigned bit;
    unsigned size, grow;
    int err;

    if (name == NULL) {
        name = "";
    } else if (*name == '\0') {
        errno = EINVAL;
        return NULL;
    }
    req.strmask = 63;
    req.mask = 0;
    for (f = iom_query_fields; f != &iom_query_fields[3]; f++) {
        req.mask |= 1 << f->bit;
        req.sizes[f->bit] = f->size;
    }
    if ((buf = result) == NULL) {
        if ((buf = malloc(sizeof(*buf))) == NULL)
            return NULL;
        if ((buf->data = malloc(1024)) == NULL)
            buf->size = 0;
        else
            buf->size = 1024;
    }
    SETIOV(&siov[0], &req, sizeof(req));
    SETIOV(&siov[1], name, strlen(name) + 1);
    SETIOV(&riov[0], &reply, sizeof(reply));
again:
    req.size = buf->size;
    SETIOV(&riov[1], buf->data, buf->size);
    if ((err = devctlv(fd, DCMD_IOM_QUERY, 2, 2, siov, riov, NULL)) != 0) {
        errno = err;
        return NULL;
    }
    if (reply.size > buf->size) {
        grow = reply.size + reply.size / 4;
        size = grow + 64;
        if ((data = realloc(buf->data, size)) == NULL) {
            if ((data = realloc(buf->data, size = reply.size)) == NULL)
                return NULL;
        }
        buf->data = data;
        buf->size = size;
        goto again;
    }
    p = buf->data;
    for (f = iom_query_fields; f != &iom_query_fields[3]; f++) {
        bit = f->bit;
        field = (char **)((char *)buf + f->offset);
        if (reply.mask & 1U << bit) {
            *field = p;
            p += reply.sizes[bit];
        } else {
            *field = NULL;
        }
    }
    if (reply.strmask != 0) {
        strings = buf->strings;
        for (i = 0; i < 6; i++) {
            if (reply.strmask & 1U << i) {
                s = p;
                p += strlen(p) + 1;
            } else {
                s = NULL;
            }
            strings[i] = s;
        }
    }
    buf->id = reply.id;
    return buf;
}

