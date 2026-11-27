/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
static inline bool NV_FAILED(int r) { return r < 0; }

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
    int pcr_valid;
    long long pcr;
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
    char q[0x4c];
    NvTsInfo i;
    NvTsTime t;
};

int nv_file_read_at(void *f, unsigned long long pos, unsigned char *buf, unsigned long long size, unsigned long long *len) __asm__("FUN_0819cd00");
int nv_ts_check_hdr(NvTsSrc *s, const unsigned char *p) __asm__("FUN_080e9b40");

int nv_ts_find_pcr(NvTsSrc *s, unsigned long long pos, long long *pcr) __asm__("FUN_080e9c60");
int nv_ts_find_pcr(NvTsSrc *s, unsigned long long pos, long long *pcr)
{
    unsigned char buf[0xbc];
    unsigned long long n;
    int r = nv_file_read_at(s->file, pos, buf, 0xbc, &n);
    if (__builtin_expect(NV_FAILED(r), 0))
        return 0;
    if (!nv_ts_check_hdr(s, buf))
        return 0;
    NvTsDemux *d = s->demux;
    s->i.pcr_valid = 0;
    s->i.err = 0;
    d->parse(buf, 0xbc);
    if (NV_FAILED(s->i.err))
        return 0;
    if (!s->i.pcr_valid)
        return 0;
    *pcr = s->i.pcr;
    return 1;
}
