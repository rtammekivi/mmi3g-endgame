/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt {
    char pad[0x340];
    int id;
};

struct smlt_cfg {
    int f0;
    int id;
};

int smlt_SetId(struct smlt *t, struct smlt_cfg *c) __asm__("FUN_080b3dec");

int smlt_SetId(struct smlt *t, struct smlt_cfg *c)
{
    t->id = c->id;
    return 0;
}
