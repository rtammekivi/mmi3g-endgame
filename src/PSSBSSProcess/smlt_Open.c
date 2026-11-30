/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct smlt_ops {
    int (*f0)(struct smlt *t);
    int (*f4)(struct smlt *t);
    int (*f8)(struct smlt *t);
    int (*open)(struct smlt *t);
};

struct smlt {
    void *cb;
    void *ctx;
    int f8;
    int fc;
    void *arg;
    char pad[36 - 20];
    struct smlt_ops *ops;
};

void smlt_Notify(int ev, struct smlt *t, int status) __asm__("FUN_080b3b80");

int smlt_Open(struct smlt *t, void *cb, void *ctx, void *arg) __asm__("FUN_080b3c84");

int smlt_Open(struct smlt *t, void *cb, void *ctx, void *arg)
{
    int r;

    t->cb = cb;
    t->ctx = ctx;
    t->arg = arg;
    r = t->ops->open(t);
    if (r != 2)
        smlt_Notify(1, t, r);
    return 2;
}
