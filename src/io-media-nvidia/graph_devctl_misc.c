/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memchr=0x0804566c */
struct dev_obj {
    char pad[0xa0];
    void *h;
};

struct dev_ops {
    int (*fn[32])();
};

struct dev_hdr {
    unsigned a;
    unsigned b;
};

struct dev_q {
    long long a;
    long long b;
};

struct dev_msg {
    int x0;
    int ret_val;
    int nbytes;
    int xc;
    union {
        struct dev_hdr h;
        struct dev_q q;
        char str[1];
    } u;
};

struct dev_ctp;

void *memchr(const void *s, int c, unsigned n);

int graph_dcmd_12b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079c80");
int graph_dcmd_13(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079cc0");
int graph_dcmd_14(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079d00");
int graph_dcmd_15(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079d20");
int graph_dcmd_16(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079d60");
int graph_dcmd_17(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079d80");
int graph_dcmd_18(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079dc0");
int graph_dcmd_19(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079e00");

int graph_dcmd_12b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *d = &msg->u;

    return ops->fn[0](o->h, d, &msg->ret_val);
}

int graph_dcmd_13(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_q *q = &msg->u.q;

    msg->u.q.a = 0;
    q->b = 0;
    return ops->fn[20](o->h, q, &q->b);
}

int graph_dcmd_14(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_hdr *p = &msg->u.h;

    return ops->fn[21](o->h, p);
}

int graph_dcmd_15(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    int r = ops->fn[6](o->h, msg->u.h.a, msg->u.h.b);

    if (r < 0)
        return -1;
    msg->ret_val = r;
    return 0;
}

int graph_dcmd_16(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    return ops->fn[1](o->h, msg->u.h.a);
}

int graph_dcmd_17(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    return ops->fn[2](o->h, msg->u.h.a, &msg->u.h.b);
}

int graph_dcmd_18(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    unsigned *b = &msg->u.h.b;

    msg->u.h.b = 0;
    return f->fn[3](o->h, msg->u.h.a, b);
}

int graph_dcmd_19(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    char *name = msg->u.str;
    char *value;

    if (len == 0 || name[len - 1] || (value = memchr(name, 0, len)) == name)
        return 22;
    value++;
    return f->fn[0](o->h, name, value);
}
