/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct smlt_ops {
    int (*f0)(struct smlt *t);
    int (*f4)(struct smlt *t);
    int (*f8)(struct smlt *t);
    int (*f12)(struct smlt *t);
    int (*f16)(struct smlt *t);
    int (*abort)(struct smlt *t);
};

struct smlt {
    char pad[36];
    struct smlt_ops *ops;
};

int smlt_Abort(struct smlt *t) __asm__("FUN_080b3b44");

int smlt_Abort(struct smlt *t)
{
    return t->ops->abort(t);
}
