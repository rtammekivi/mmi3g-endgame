/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvTsPos {
    long long pos;
    int valid;
    int x12;
};

struct NvTsTime {
    unsigned long long start;
    long long cur;
    long long base;
};

struct NvTsSrc {
    virtual void v0();
    char pad4[0x1f8];
    NvTsTime t;
};

int nv_ts_get_pos(NvTsSrc *s, NvTsPos *o) __asm__("FUN_080e9580");
int nv_ts_get_pos(NvTsSrc *s, NvTsPos *o)
{
    o->pos = s->t.start;
    o->valid = s->t.start != 0;
    o->x12 = 0;
    return 0;
}
