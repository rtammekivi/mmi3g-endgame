/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c memcpy=0x0804524c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char s_m_pt[] __asm__("s_082ae808");
extern const char s_assert[] __asm__("s_082ae7c8");
extern const char s_not_m_pt[];
extern const char s_nvptr_h[] __asm__("s_082ae810");

#define NV_STDERR ((void *)0x08380678)

static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        !m_pT || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x6a, s_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    operator T *()  { return m_pT; }
    T *get() { return m_pT; }
    void Release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->release();
        }
    }
};

struct NvTsObj {
    virtual void v0();
    virtual int release();
    int x4;
    int x8;
    unsigned char *data;
    unsigned len;
    long long pts;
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
    NvPtr<NvTsObj> oa;
    NvPtr<NvTsObj> ob;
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
int nv_bq_get(void *q, NvTsObj **out) __asm__("FUN_08106bc0");
int nv_ts_ready(NvTsSrc *s) __asm__("FUN_080f7780");
int nv_ts_done(NvTsSrc *s, int r) __asm__("FUN_080ea5c0");
int nv_ts_check_hdr(NvTsSrc *s, const unsigned char *p) __asm__("FUN_080e9b40");

int nv_ts_put_video(NvTsSrc *s, const unsigned char *data, unsigned len, int id, int has_pts, long long pts, long long dts, int x, int flush) __asm__("FUN_080e9d40");
int nv_ts_put_video(NvTsSrc *s, const unsigned char *data, unsigned len, int id, int has_pts, long long pts, long long dts, int x, int flush)
{
    int *pv = &s->i.pcr_valid;
    if (!*pv || nv_ts_ready(s) != 1)
        return nv_ts_done(s, 0);
    int r;
    NvTsObj *o = s->i.oa.m_pT;
    if (o && (flush || o->len + len > 0xfff)) {
        r = s->ctl->put_a(s->i.oa.get());
        if (r == (int)0x80000012)
            return nv_ts_done(s, r);
        if (NV_FAILED(r)) {
            s->i.oa.Release();
            return nv_ts_done(s, r);
        }
        s->i.oa.Release();
    }
    if (!s->i.oa.get()) {
        r = nv_bq_get(s->q, &s->i.oa);
        if (r < 0)
            return nv_ts_done(s, r);
        s->i.oa->len = 0;
    }
    memcpy(s->i.oa->data + s->i.oa->len, data, len);
    s->i.oa->len += len;
    if (has_pts)
        s->i.oa->pts = pts - (s->i.pcr - s->t.cur);
    return nv_ts_done(s, 3);
}
