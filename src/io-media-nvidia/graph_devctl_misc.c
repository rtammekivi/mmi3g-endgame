/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memchr=0x0804566c malloc=0x08045300 free=0x08045e64 */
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

struct md_hdr {
    unsigned short a;
    unsigned char b;
    unsigned char c;
    unsigned short d;
    unsigned short e;
};

struct dev_msg {
    int x0;
    int ret_val;
    int nbytes;
    int xc;
    union {
        struct dev_hdr h;
        struct dev_q q;
        struct md_hdr m;
        char str[1];
    } u;
};

struct dev_ctp;

void *memchr(const void *s, int c, unsigned n);

struct md_str {
    int n;
    int len;
    unsigned *s;
};

struct md_set {
    const unsigned char *str[16];
    struct md_hdr h;
    char pad[16];
};

void *malloc(unsigned n);
void free(void *p);
int utf8_decode(const unsigned char *s, unsigned n, unsigned *out) __asm__("FUN_080796c0");
int graph_md_set(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079e60");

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

int graph_md_set(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct md_set md;
    struct md_str st[16];
    struct dev_ops *f = ops;
    struct md_hdr *h = &msg->u.m;
    const unsigned char *s;
    const unsigned char *start;
    unsigned *buf;
    const unsigned char **p;
    unsigned *cur;
    struct md_str *e;
    unsigned cnt;
    unsigned i;
    int k;
    int r = 22;

    if (len <= 23)
        goto out;
    s = (const unsigned char *)(&msg->u.m + 1);
    i = 16;
    cnt = 0;
    md.h.a = h->a;
    md.h.b = msg->u.m.b;
    md.h.c = msg->u.m.c;
    md.h.d = msg->u.m.d;
    md.h.e = msg->u.m.e;
    len -= 8;
    do {
        if (*s != 0xff) {
            while ((k = utf8_decode(s, len, 0)) > 0) {
                len -= k;
                s += k;
                cnt++;
            }
            if (k < 0)
                return 88;
            cnt++;
        }
        s++;
        len--;
        if (len < --i)
            return 22;
    } while (i);
    if (len)
        goto out;
    buf = 0;
    if (cnt && (buf = malloc(cnt * 4)) == 0)
        goto out;
    p = md.str;
    cur = buf;
    s = (const unsigned char *)(h + 1);
    for (i = 0; i < 16; i++) {
        e = &st[i];
        if (*s == 0xff) {
            e->n = 0;
            e->len = 0;
            e->s = 0;
            start = 0;
            s++;
        } else {
            start = s;
            e->s = cur;
            while ((k = utf8_decode(s, -1, cur++)) > 0)
                s += k;
            s++;
            if (*e->s == 0xfeff) {
                e->s++;
                start += 3;
            }
            e->len = s - start + 1;
            e->n = cur - e->s;
        }
        *p++ = start;
    }
    r = f->fn[1](o->h, &md, st);
    if (r)
        r = 5;
    free(buf);
out:
    return r;
}
