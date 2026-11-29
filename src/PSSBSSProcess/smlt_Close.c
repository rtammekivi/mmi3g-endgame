/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct smlt_ops {
    int (*f0)(struct smlt *t);
    int (*close)(struct smlt *t);
};

struct smlt {
    char pad[36];
    struct smlt_ops *ops;
};

int smlt_Close(struct smlt *t) __asm__("FUN_080b3b30");

int smlt_Close(struct smlt *t)
{
    return t->ops->close(t);
}
