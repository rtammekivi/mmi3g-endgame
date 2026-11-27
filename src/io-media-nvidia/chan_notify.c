/* asmtree-cflags: -gcc=2.95 -O2 */
struct notify_ops {
    char pad[108];
    void (*f108)(void *flt, int cmd, void *arg, int len);
    void (*f112)(void *flt, int cmd, void *arg, int len);
    void (*f116)(void *flt, int cmd, void *arg, int len);
    void (*f120)(void *flt, int cmd, void *arg, int len);
};

struct notify_chan {
    char pad[0x470];
    void *filter;
    char pad2[12];
    struct notify_ops *ops;
};

void FUN_0808dcc0(struct notify_chan *c, int *arg)
{
    void *flt = c->filter;
    struct notify_ops *ops = c->ops;

    if (ops->f108) {
        arg[0] = 1;
        arg[1] = 0;
        arg[2] = 2;
        ops->f108(flt, 1, arg, 24);
    }
}

void FUN_0808dd00(struct notify_chan *c, int *arg)
{
    void *flt = c->filter;
    struct notify_ops *ops = c->ops;

    if (ops->f112) {
        arg[0] = 1;
        arg[1] = 0;
        *(long long *)&arg[2] = 0;
        ops->f112(flt, 6, arg, 16);
    }
}

void FUN_0808dd40(struct notify_chan *c, void *arg)
{
    void *flt = c->filter;
    struct notify_ops *ops = c->ops;

    if (ops->f116)
        ops->f116(flt, 7, arg, 8);
}

void FUN_0808dd80(struct notify_chan *c, void *arg)
{
    void *flt = c->filter;
    struct notify_ops *ops = c->ops;

    if (ops->f120)
        ops->f120(flt, 8, arg, 8);
}

unsigned long long FUN_0808ddc0(int whence, long long off, long long *out, long long cur, long long size)
{
    unsigned err = 0;

    switch (whence) {
    case 0:
        *out = off;
        break;
    case 1:
        *out = cur + off;
        break;
    case 2:
        if (size)
            *out = size + off;
        else
            err = 4002;
        break;
    default:
        err = 22;
        break;
    }
    return err;
}
