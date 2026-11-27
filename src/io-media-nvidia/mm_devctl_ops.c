/* asmtree-cflags: -gcc=2.95 -O1 */
struct dev_obj {
    char pad[0xa0];
    void *h;
    void *xa4;
    void *h2;
};

struct dev_ops {
    int (*fn[32])();
};

struct dev_hdr {
    unsigned a;
    unsigned b;
    char data[1];
};

struct dev_q {
    long long a;
    long long b;
};

struct dev_v {
    long long a;
    long long b;
    long long c;
};

struct dev_sel {
    unsigned short id;
    unsigned short id2;
    int pad;
    struct dev_v v;
};

struct dev_ev {
    long long v;
    unsigned short id;
    unsigned short id2;
};

struct dev_info {
    long long f0;
    long long f1;
    long long f2;
    long long f3;
    long long f4;
    long long f5;
    long long f6;
};

struct dev_s {
    long long a;
    int b;
};

struct dev_msg {
    int x0;
    int ret_val;
    int nbytes;
    int xc;
    union {
        struct dev_hdr h;
        struct dev_q q;
        struct dev_sel sel;
        struct dev_ev ev;
        struct dev_info info;
        struct dev_s s;
        char str[1];
    } u;
};

struct dev_ctp {
    char pad[0x54];
    void *iov_base;
    unsigned iov_len;
};

int dcmd_nosys(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a080");
int dcmd_ev_set(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a0a0");
int dcmd_ev_set2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a0e0");
int dcmd_pair(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a120");
int dcmd_ptr1(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a160");
int dcmd_sel_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a180");
int dcmd_sel_get2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a1c0");
int dcmd_ptr0(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a220");
int dcmd_ptr0b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a240");
int dcmd_ptr0c(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a260");
int dcmd_info_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a280");
int dcmd_id_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a2e0");
int dcmd_clear7(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a320");
int dcmd_read7(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a360");
int dcmd_ptr8(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a3c0");
int dcmd_s_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a3e0");
int dcmd_ptr3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a420");
int dcmd_ptr2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a440");
int dcmd_q3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a460");
int dcmd_q4(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a4a0");
int dcmd_q5(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a4e0");
int graph_dcmd_5(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_0807a520");

int dcmd_nosys(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    return 89;
}

int dcmd_ev_set(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    return ops->fn[4](o->h, msg->u.ev.id, msg->u.ev.v);
}

int dcmd_ev_set2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    return ops->fn[5](o->h, msg->u.ev.id, msg->u.ev.id2, msg->u.ev.v);
}

int dcmd_pair(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *d = &msg->u;

    return ops->fn[6](o->h, d, msg->u.str + 32);
}

int dcmd_ptr1(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[1](o->h, p);
}

int dcmd_sel_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_sel *p = &msg->u.sel;
    struct dev_v *v = &p->v;

    msg->u.sel.v.a = 0;
    v->b = 0;
    return f->fn[2](o->h, p->id, v);
}

int dcmd_sel_get2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_sel *p = &msg->u.sel;
    struct dev_v *v = &p->v;

    msg->u.sel.v.a = 0;
    v->b = 0;
    v->c = 0;
    return f->fn[3](o->h, p->id, msg->u.sel.id2, v);
}

int dcmd_ptr0(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[0](o->h, p);
}

int dcmd_ptr0b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[0](o->h, p);
}

int dcmd_ptr0c(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[0](o->h, p);
}

int dcmd_info_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_info *p = &msg->u.info;
    unsigned id = msg->u.h.a;

    msg->u.info.f0 = 0;
    p->f1 = 0;
    p->f2 = 0;
    p->f3 = 0;
    p->f4 = 0;
    p->f5 = 0;
    p->f6 = 0;
    return f->fn[1](o->h, id, p);
}

int dcmd_id_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    void *p = &msg->u;
    unsigned id = msg->u.h.a;

    msg->u.h.a = 0;
    return f->fn[2](o->h, id, p);
}

int dcmd_clear7(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    void *p = &msg->u;

    msg->u.h.a = 0;
    return f->fn[7](o->h, p);
}

int dcmd_read7(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;
    int r;
    unsigned n;

    r = ops->fn[7](o->h, p, len);
    if (r < 0)
        return 5;
    n = len;
    msg->ret_val = r;
    if (r < n)
        n = r;
    msg->nbytes = n;
    ctp->iov_base = msg;
    ctp->iov_len = n + 16;
    return -1;
}

int dcmd_ptr8(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[8](o->h, p);
}

int dcmd_s_get(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_s *p = &msg->u.s;

    msg->u.s.a = 0;
    p->b = 0;
    return f->fn[1](o->h, p);
}

int dcmd_ptr3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[3](o->h, p);
}

int dcmd_ptr2(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    void *p = &msg->u;

    return ops->fn[2](o->h, p);
}

int dcmd_q3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;

    return f->fn[3](o->h, msg->u.h.a, msg->u.h.b);
}

int dcmd_q4(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;

    return f->fn[4](o->h, msg->u.h.a, msg->u.h.b);
}

int dcmd_q5(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;

    return f->fn[5](o->h, msg->u.h.a, msg->u.h.b);
}

int graph_dcmd_5(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_hdr *p = &msg->u.h;
    int r;
    unsigned n;

    r = f->fn[5](o->h2, msg->u.h.data, msg->u.h.a, p, p->b);
    if (r < 0)
        return 5;
    n = p->b;
    msg->ret_val = r;
    if (r < n)
        n = r;
    msg->nbytes = n;
    ctp->iov_base = msg;
    ctp->iov_len = n + 16;
    return -1;
}
