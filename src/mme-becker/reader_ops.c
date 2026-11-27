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

void reader_get_info(struct reader_ctx *c, int *info)
{
    void *cookie = c->cookie;
    struct reader_ops *ops = c->ops;

    if (ops->cb6c) {
        info[1] = 0;
        info[0] = 1;
        info[2] = 2;
        ops->cb6c(cookie, 1, info, 24);
    }
}

struct reader_status {
    int type;
    int f4;
    int64_t pos;
};

void reader_get_status(struct reader_ctx *c, struct reader_status *st)
{
    void *cookie = c->cookie;
    struct reader_ops *ops = c->ops;

    if (ops->cb70) {
        st->type = 1;
        st->f4 = 0;
        st->pos = 0;
        ops->cb70(cookie, 6, st, 16);
    }
}
