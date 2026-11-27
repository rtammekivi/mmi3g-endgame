/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
struct NvG {
    void *vt;
    char pad4[0x324];
    unsigned long long x328;
    unsigned long long x330;
    unsigned long long x338;
    char pad340[0x10];
    int x350;
    char pad354[0x234];
    int x588;
};

struct NvGTime {
    unsigned long long pos;
    int valid;
    int x12;
};

int nv_src_g_get_time(NvG *s, NvGTime *t) __asm__("FUN_080fb3c0");
int nv_src_g_get_time(NvG *s, NvGTime *t)
{
    t->pos = s->x330 * 9 / 1000;
    int v = 0;
    if (s->x350 && (s->x588 || (s->x330 && s->x328)))
        v = 1;
    t->valid = v;
    t->x12 = 1;
    return 0;
}
