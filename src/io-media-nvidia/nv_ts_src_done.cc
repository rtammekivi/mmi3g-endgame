/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvTsPcr {
    int x0[6];
    int valid;
    long long pcr;
    int x36[2];
    int err;
};

struct NvTsSrc {
    char x0[0x1bc];
    NvTsPcr t;
};

int nv_ts_done(NvTsSrc *s, int r) __asm__("FUN_080ea5c0");

int nv_ts_ea4a0(NvTsSrc *s) __asm__("FUN_080ea4a0");
int nv_ts_ea4a0(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea4c0(NvTsSrc *s) __asm__("FUN_080ea4c0");
int nv_ts_ea4c0(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea4e0(NvTsSrc *s) __asm__("FUN_080ea4e0");
int nv_ts_ea4e0(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea500(NvTsSrc *s) __asm__("FUN_080ea500");
int nv_ts_ea500(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea520(NvTsSrc *s) __asm__("FUN_080ea520");
int nv_ts_ea520(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea540(NvTsSrc *s) __asm__("FUN_080ea540");
int nv_ts_ea540(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea560(NvTsSrc *s) __asm__("FUN_080ea560");
int nv_ts_ea560(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea580(NvTsSrc *s) __asm__("FUN_080ea580");
int nv_ts_ea580(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_ea5a0(NvTsSrc *s) __asm__("FUN_080ea5a0");
int nv_ts_ea5a0(NvTsSrc *s)
{
    return nv_ts_done(s, 0);
}

int nv_ts_done(NvTsSrc *s, int r)
{
    if (NV_FAILED(r)) {
        NvTsPcr *t = &s->t;
        if (!NV_FAILED(t->err))
            t->err = r;
    }
    return r;
}
