/* asmtree-cflags: -gcc=2.95 -O1 -fforce-addr */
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

int graph_dcmd_3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_08079260");
int graph_dcmd_3b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops) __asm__("FUN_080792c0");

int graph_dcmd_3(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_ops *f = ops;
    char *data = msg->data;
    struct dev_hdr *p = &msg->h;
    char *value = data + p->b;

    if (len != sizeof(*p) + p->a + p->b || p->a < 2)
        return 22;
    return f->fn[2](o->h, value, data, p->b);
}

int graph_dcmd_3b(struct dev_ctp *ctp, struct dev_msg *msg, unsigned len, struct dev_obj *o, struct dev_ops *ops)
{
    struct dev_hdr *p = &msg->h;
    char *data = msg->data;
    char *value = data + p->b;

    if (len != p->b + (msg->h.a + sizeof(*p)) || msg->h.a < 2)
        return 22;
    return ops->fn[3](o->h2, value, data, p->b);
}
