/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    virtual void fail(int err);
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

struct NvTsBase {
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
    char pad4[0x78];
};

struct NvTsHost {
    int x0[4];
    NvTsCtl *ctl;
    union {
        NvTsDemux *demux;
        int demux_i;
    };
    int PutA(NvTsObj *o) { return ctl->put_a(o); }
    int PutB(NvTsObj *o) { return ctl->put_b(o); }
    int Done() { return ctl->done(); }
    void Fail(int r) { ctl->fail(r); }
    int Parse(unsigned char *p, int n) { return demux->parse(p, n); }
};

struct NvTsSrc : NvTsBase, NvTsHost {
    char file[0x18];
    unsigned char pkt[0xbc];
    union {
        unsigned char *rp;
        int rp_i;
    };
    int rlen;
    char pad170[0x4c];
    NvTsInfo i;
    NvTsTime t;
    int process() __asm__("FUN_080e97e0");
};

static inline void nv_release(NvTsObj **pp)
{
    if (__builtin_expect(*pp != 0, 1)) {
        NvTsObj *o = *pp;
        *pp = 0;
        o->release();
    }
}

int nv_file_read(void *f, int size, int x, unsigned char *buf, int *len) __asm__("FUN_0819cb20");
int nv_src_notify(NvTsSrc *s, int x) __asm__("FUN_080f77a0");

int NvTsSrc:: process()
{
    int r;
    if (i.eof) {
        NvTsObj **pp;
        pp = &i.oa;
        if (__builtin_expect(*pp != 0, 1)) {
            r = PutA(*pp);
            if (r == (int)0x80000012)
                return 0;
            if (NV_FAILED(r)) {
                nv_release(pp);
                Fail(r);
                goto out;
            }
            nv_release(pp);
        }
        pp = &i.ob;
        if (__builtin_expect(*pp != 0, 1)) {
            r = PutB(*pp);
            if (r == (int)0x80000012)
                return 0;
            if (__builtin_expect(NV_FAILED(r), 1)) {
                nv_release(pp);
                Fail(r);
                goto out;
            }
            nv_release(pp);
        }
        Done();
        goto out;
    }
    if (rlen == 0) {
        int n[2];
        r = nv_file_read(file, 0xbc, 0, pkt, n);
        if (r == (int)0x8000001c) {
            i.eof = 1;
            return 1;
        }
        if (r < 0)
            {
            Fail(r);
            goto out;
        }
        rp = pkt;
        rlen = n[0];
    }
    {
        unsigned char *q = rp;
        int l = rlen;
        i.err = 0;
        int used = Parse(q, l);
        int e = i.err;
        if (e == (int)0x80000012)
            return 0;
        if (e < 0) {
            Fail(e);
            goto out;
        }
        rp += used;
        rlen -= used;
        return 1;
    }
fail:
    Fail(r);
out:
    nv_src_notify(this, 0);
    return 1;
}
