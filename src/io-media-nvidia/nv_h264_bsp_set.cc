/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_sps {
    int w[0x41c / 4];
};

struct gc_pps {
    int w[0xc1c / 4];
};

struct gc_bsp {
    int vptr;
    int x4;
    gc_sps sps;
    long long t;
    gc_pps pps;
};

int gc_set_sps(gc_bsp *p, const gc_sps *s) __asm__("FUN_081de120");
int gc_set_time(gc_bsp *p, const long long *t) __asm__("FUN_081de140");
int gc_set_pps(gc_bsp *p, const gc_pps *s) __asm__("FUN_081de160");

int gc_set_sps(gc_bsp *p, const gc_sps *s)
{
    p->sps = *s;
    return 0;
}

int gc_set_time(gc_bsp *p, const long long *t)
{
    p->t = *t;
    return 0;
}

int gc_set_pps(gc_bsp *p, const gc_pps *s)
{
    p->pps = *s;
    return 0;
}
