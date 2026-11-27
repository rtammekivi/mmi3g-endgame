/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSrcFmt {
    char pad0[8];
    int x8;
    int x12;
    int x16;
    unsigned rate;
    unsigned start;
    unsigned size;
    unsigned block;
};

struct NvSrcD {
    void *vt;
    char pad4[0xa4];
    char ev[0x14];
    NvSrcFmt fmt;
};

struct NvSrcInfo {
    int size;
    int x4;
    int x8;
    int a;
    int c;
    int b;
    int pad[8];
    int valid;
};

struct NvDur {
    long long t;
    int a;
    int b;
};

int nv_src_d_duration(NvSrcD *s, NvDur *d) __asm__("FUN_080e4fc0");
int nv_src_d_duration(NvSrcD *s, NvDur *d)
{
    NvSrcFmt *f = &s->fmt;
    long long n = f->size / f->block;
    d->t = n * 90000 / f->rate;
    d->a = 1;
    d->b = 1;
    return 0;
}

int nv_src_d_one(NvSrcD *s) __asm__("FUN_080e5040");
int nv_src_d_one(NvSrcD *s)
{
    return 1;
}

int nv_src_d_get_info(NvSrcD *s, NvSrcInfo *i) __asm__("FUN_080e5060");
int nv_src_d_get_info(NvSrcD *s, NvSrcInfo *i)
{
    i->size = 31;
    i->x8 = s->fmt.x8;
    i->b = s->fmt.x16;
    i->a = s->fmt.x12;
    i->c = s->fmt.rate;
    i->valid = 1;
    return 0;
}
