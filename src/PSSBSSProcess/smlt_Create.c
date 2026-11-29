/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_cfg {
    int f0;
    unsigned char kind;
    unsigned char mode;
};

struct smlt;

struct smlt_ops {
    struct smlt *(*create)(struct smlt_cfg *c);
};

struct smlt {
    char pad[20];
    int f20;
    int f24;
    int f28;
    struct smlt_cfg *cfg;
    struct smlt_ops *ops;
};

struct smlt *smlt_Create(struct smlt_ops *ops, struct smlt_cfg *c) __asm__("FUN_080b3ad0");

struct smlt *smlt_Create(struct smlt_ops *ops, struct smlt_cfg *c)
{
    struct smlt *t;

    if (c->kind == 1 && ((unsigned char)(c->mode - 1) > 1 & c->mode != 4))
        return 0;    t = ops->create(c);
    if (t == 0)
        return 0;
    t->ops = ops;
    t->cfg = c;
    t->f24 = 1;
    t->f20 = 1;
    return t;
}
