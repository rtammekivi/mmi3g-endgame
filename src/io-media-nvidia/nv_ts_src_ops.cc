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

int nv_ts_set_fourcc(NvTsSrc *s, char *fmt) __asm__("FUN_080e9760");
int nv_ts_set_fourcc(NvTsSrc *s, char *fmt)
{
    *(int *)(fmt + 0x440) = 0x4745504d;
    return 0;
}

int nv_ts_get_codec(NvTsSrc *s, int *out) __asm__("FUN_080e9780");
int nv_ts_get_codec(NvTsSrc *s, int *out)
{
    int t = s->i.type;
    if (t == 0xff)
        return 1;
    int v;
    if (t != 0xbd) {
        if (__builtin_expect(t != 0xc0, 0))
            return 0x80000018;
        v = 29;
    } else
        v = 28;
    *out = v;
    return 0;
}
