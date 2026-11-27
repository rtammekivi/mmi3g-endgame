/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 __fpscr_values=0x0837a6b4 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvCdSrc {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x3c];
    char ev[0x30];
    unsigned long long size;
};

struct NvCdFmt {
    char pad0[8];
    unsigned pos;
    unsigned skip;
    unsigned step0;
    volatile unsigned step;
};

struct NvCdSrcS {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x3c];
    char ev[0x34];
    NvCdFmt fmt;
};

long long __divdi3(long long a, long long b) __asm__("__divdi3_i4");
int nv_cd_seek(void *e, unsigned long long pos) __asm__("FUN_0819dc60");
int nv_cd_speed(void *e, int normal) __asm__("FUN_0819fc20");

int nv_cd_src_seek(NvCdSrc *s, long long t, long long *out) __asm__("FUN_080f4020");
int nv_cd_src_seek(NvCdSrc *s, long long t, long long *out)
{
    unsigned long long v = (t * 44100 / 90000) << 2;
    if (__builtin_expect(v >= s->size, 0))
        return 0x8000000f;
    int r = nv_cd_seek(s->ev, v);
    if (NV_FAILED(r))
        return r;
    *out = t;
    return 0;
}

int nv_cd_src_set_speed(NvCdSrcS *s, float speed) __asm__("FUN_080f40c0");
int nv_cd_src_set_speed(NvCdSrcS *s, float speed)
{
    s->speed = speed;
    nv_cd_speed(s->ev, speed == 1.0);
    float sp = s->speed;
    if (sp == 1.0) {
        s->fmt.skip = 0;
        s->fmt.pos = 0;
        s->fmt.step = 1;
        s->fmt.step0 = 1;
        return 0;
    }
    if (sp == 0.0) {
        s->fmt.skip = 0;
        s->fmt.pos = 0;
        s->fmt.step = 0;
        s->fmt.step0 = 0;
        return 0;
    }
    s->fmt.step = 22;
    float f = s->speed;
    if (f > 0.0)
        s->fmt.skip = s->fmt.step * ((unsigned)(f + 0.99) - 1);
    else if (f < 0.0)
        s->fmt.skip = s->fmt.step * ((unsigned)(-f + 0.99) + 1);
    s->fmt.pos = s->fmt.skip;
    s->fmt.step0 = s->fmt.step;
    return 0;
}
