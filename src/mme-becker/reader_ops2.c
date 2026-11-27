#include <stdint.h>

struct reader_ops {
    char pad[0x6c];
    void (*cb6c)(void *, int, void *, int);
    void (*cb70)(void *, int, void *, int);
    void (*cb74)(void *, int, void *, int);
    void (*cb78)(void *, int, void *, int);
};

struct reader_ctx {
    char pad[0x470];
    void *cookie;
    char pad2[12];
    struct reader_ops *ops;
};

void reader_set_a(struct reader_ctx *c, void *p)
{
    void *cookie = c->cookie;
    struct reader_ops *ops = c->ops;

    if (ops->cb74)
        ops->cb74(cookie, 7, p, 8);
}

void reader_set_b(struct reader_ctx *c, void *p)
{
    void *cookie = c->cookie;
    struct reader_ops *ops = c->ops;

    if (ops->cb78)
        ops->cb78(cookie, 8, p, 8);
}

uint64_t reader_seek_calc(int whence, int64_t off, int64_t *out, int64_t cur, int64_t size)
{
    int r = 0;

    switch (whence) {
    case 0:
        *out = off;
        break;
    case 1:
        *out = off + cur;
        break;
    case 2:
        if (size != 0)
            *out = off + size;
        else
            r = 0xfa2;
        break;
    default:
        r = 22;
        break;
    }
    return r;
}
