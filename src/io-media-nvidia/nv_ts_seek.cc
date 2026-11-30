/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
struct NvTsPos {
    long long pos;
    int valid;
    int x12;
};

struct NvTsObj {
    virtual void v0();
    virtual int release();
};

struct NvTsCtl {
    virtual void v0();
    virtual void v1();
    virtual int put_a(NvTsObj *o);
    virtual int put_b(NvTsObj *o);
    virtual void v4();
    virtual int done();
    virtual int fail(int err);
};

struct NvTsDemux {
    virtual int open();
    virtual void v1();
    virtual int reset();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int parse(unsigned char *p, int len);
};

struct NvTsInfo {
    char pad0[8];
    NvTsObj *oa;
    NvTsObj *ob;
    unsigned long long rate;
    int x1d4;
    char pad1d8[8];
    int type;
    int eof;
    int err;
    unsigned long long first;
    unsigned long long last;
};

struct NvTsTime {
    unsigned long long start;
    long long cur;
    long long base;
};

struct NvTsSrc {
    virtual void v0();
    char pad4[0x88];
    NvTsCtl *ctl;
    NvTsDemux *demux;
    char file[0x18];
    unsigned char pkt[0xbc];
    unsigned char *rp;
    int rlen;
    char pad170[0x4c];
    NvTsInfo i;
    NvTsTime t;
};

int nv_file_seek(void *f, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ts_find_pcr(NvTsSrc *s, unsigned long long pos, long long *pcr) __asm__("FUN_080e9c60");

int nv_ts_seek(NvTsSrc *s, long long t, long long *out) __asm__("FUN_080e95c0");
int nv_ts_seek(NvTsSrc *s, long long t, long long *out)
{
    if (s->t.start == 0)
        return 0x8000000a;
    unsigned long long pos = s->i.rate * t / s->t.start;
    if (__builtin_expect(pos < s->i.first, 1)) {
        pos = s->i.first;
    } else {
        if (pos > s->i.last)
            return 0x8000000f;
        pos = (pos - s->i.first) / 188 * 188 + s->i.first;
    }
    unsigned long long end = pos + 0x1cafc0;
    if (end > s->i.last)
        end = s->i.last;
    long long pcr = 0;
    for (; pos <= end; pos += 188)
        if (nv_ts_find_pcr(s, pos, &pcr))
            goto found;
    return 0x8000000a;
found:
    int r = nv_file_seek(s->file, pos);
    if (r < 0)
        return r;
    long long v = pcr - s->t.base;
    s->t.cur = v;
    *out = v;
    return 0;
}
