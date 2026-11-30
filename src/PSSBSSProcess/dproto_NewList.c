/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_list {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");

int dproto_NewList(struct dproto_list **out) __asm__("FUN_080af31c");

int dproto_NewList(struct dproto_list **out)
{
    struct dproto_list *l;

    if (!out)
        return -2;
    l = internStarRec_PAL_malloc(sizeof *l);
    *out = l;
    if (!l)
        return -1;
    l->f0 = 0;
    l->f4 = 0;
    l->f8 = -1;
    l->f12 = 0;
    l->f16 = 0;
    l->f20 = 0;
    l->f24 = 0;
    l->f28 = 0;
    l->f32 = 0;
    return 0;
}
