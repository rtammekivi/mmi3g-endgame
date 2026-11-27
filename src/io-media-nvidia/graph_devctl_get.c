/* asmtree-cflags: -gcc=2.95 -O1 */
struct dattr {
    char pad[18];
    unsigned short flags;
    char pad1[24 - 20];
    long long a;
    long long b;
};

struct dev_obj {
    char pad[0x70];
    struct dattr *attr;
    char pad1[0xa0 - 0x74];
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
};

struct dev_msg {
    int x0;
    int ret_val;
    int nbytes;
    int xc;
    struct dev_hdr h;
    char data[1];
};

struct dev_ctp {
    char pad[0x54];
    void *iov_base;
    unsigned iov_len;
};

int graph_dcmd_4(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079320");
int graph_dcmd_4b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_080793c0");
int graph_dcmd_f(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079460");
int graph_dcmd_10(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079480");
int graph_dcmd_11(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o) __asm__("FUN_080794a0");
int graph_dcmd_11b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o) __asm__("FUN_08079500");

int graph_dcmd_4(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    struct dev_hdr *p = &msg->h;
    struct dev_hdr *in = p;
    char *data = msg->data;
    unsigned size = p->b;
    int r;
    unsigned n;

    if (len < sizeof(*p) + msg->h.a || len < size || (len > sizeof(*p) + msg->h.a && len > size) || in->a < 2
        || data[in->a - 1])
        return 22;
    r = f->fn[3](o->h, data, p, size);
    if (r < 0)
        return 5;
    n = size;
    msg->ret_val = r;
    if (r < n)
        n = r;
    msg->nbytes = n;
    ctp->iov_base = msg;
    ctp->iov_len = n + 16;
    return -1;
}

int graph_dcmd_4b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_hdr *p = &msg->h;
    struct dev_hdr *in = p;
    char *data = msg->data;
    unsigned size = p->b;
    int r;
    unsigned n;

    if (len < sizeof(*p) + msg->h.a || len < size || (len > sizeof(*p) + msg->h.a && len > size) || in->a < 2
        || data[in->a - 1])
        return 22;
    r = ops->fn[4](o->h2, data, p, size);
    if (r < 0)
        return 5;
    n = size;
    msg->ret_val = r;
    if (r < n)
        n = r;
    msg->nbytes = n;
    ctp->iov_base = msg;
    ctp->iov_len = n + 16;
    return -1;
}

int graph_dcmd_f(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_hdr *p = &msg->h;

    return ops->fn[16](o->h, p);
}

int graph_dcmd_10(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_hdr *p = &msg->h;

    return ops->fn[17](o->h, p);
}

int graph_dcmd_11(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o)
{
    struct dattr *attr = o->attr;

    if (attr->flags & 0x2000) {
        attr->flags &= ~0x2000;
        *(long long *)&msg->h = attr->a;
        *(long long *)msg->data = attr->b;
        ctp->iov_base = msg;
        ctp->iov_len = 32;
        return -1;
    }
    return 22;
}

int graph_dcmd_11b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o)
{
    struct dattr *attr = o->attr;

    if (attr->flags & 0x2000) {
        attr->flags &= ~0x2000;
        *(long long *)&msg->h = attr->a;
        *(long long *)msg->data = attr->b;
        ctp->iov_base = msg;
        ctp->iov_len = 32;
        return -1;
    }
    return 22;
}
