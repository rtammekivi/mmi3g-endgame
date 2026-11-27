/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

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

struct NvTsHdr {
    unsigned sync : 8;
    unsigned tei : 1;
    unsigned pusi : 1;
    unsigned prio : 1;
    unsigned pid : 13;
    unsigned sc : 2;
    unsigned afc : 2;
    unsigned cc : 4;
};

struct NvTsSrc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int v17();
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

static inline void nv_release(NvTsObj **pp)
{
    if (__builtin_expect(*pp != 0, 1)) {
        NvTsObj *o = *pp;
        *pp = 0;
        o->release();
    }
}


int nv_ts_reset(NvTsSrc *s) __asm__("FUN_080e99e0");
int nv_ts_reset(NvTsSrc *s)
{
    s->i.x1d4 = 0;
    s->i.eof = 0;
    s->rlen = 0;
    s->demux->reset();
    return 0;
}

int nv_ts_release(NvTsSrc *s) __asm__("FUN_080e9a20");
int nv_ts_release(NvTsSrc *s)
{
    nv_release(&s->i.oa);
    nv_release(&s->i.ob);
    return 0;
}

int nv_ts_v17(NvTsSrc *s) __asm__("FUN_080e9a60");
int nv_ts_v17(NvTsSrc *s)
{
    return s->v17();
}

int nv_ts_check_hdr(NvTsSrc *s, const unsigned char *p) __asm__("FUN_080e9b40");

int nv_ts_find_sync(NvTsSrc *s, unsigned char *buf, unsigned len, unsigned long long *off) __asm__("FUN_080e9a80");
int nv_ts_find_sync(NvTsSrc *s, unsigned char *buf, unsigned len, unsigned long long *off)
{
    if (len <= 0x237)
        return 0;
    for (unsigned long long i = 0; i < 0xbc; i++) {
        unsigned char *p = buf + i;
        if (nv_ts_check_hdr(s, p) && nv_ts_check_hdr(s, p + 0xbc) && nv_ts_check_hdr(s, p + 0x178)) {
            *off = i;
            return 1;
        }
    }
    return 0;
}

int nv_ts_check_hdr(NvTsSrc *s, const unsigned char *p)
{
    NvTsHdr h;
    h.sync = p[0];
    h.tei = p[1] >> 7;
    h.pusi = p[1] >> 6;
    h.prio = p[1] >> 5;
    h.pid = (p[1] & 0x3f) << 8 | p[2];
    h.sc = p[3] >> 6;
    h.afc = p[3] >> 4;
    h.cc = p[3];
    if (h.sync != 0x47 || h.tei || h.pusi && h.pid == 0x1fff)
        return 0;
    if (h.afc != 1 && h.pid == 0x1fff || h.afc == 0)
        return 0;
    if (h.sc && (h.pid == 0 || h.pid == 1 || h.pid == 0x1fff))
        return 0;
    return 1;
}
