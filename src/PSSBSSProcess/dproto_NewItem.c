/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_item {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int dproto_NewItem(struct dproto_item **out) __asm__("FUN_080af360");

int dproto_NewItem(struct dproto_item **out)
{
    int ret = -2;
    struct dproto_item *p;

    if (out) {
        p = internStarRec_PAL_malloc(sizeof(*p));
        *out = p;
        ret = -1;
        if (p) {
            p->f4 = 0;
            p->f8 = 0;
            p->f12 = 0;
            p->f16 = 0;
            p->f20 = 0;
            ret = 0;
        }
    }
    return ret;
}
