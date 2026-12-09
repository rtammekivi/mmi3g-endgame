/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c memcpy=0x0804524c */
extern "C" {
int fprintf(void *f, const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n);
}

extern const char s_m_pt[] __asm__("s_082ae808");
extern const char s_assert[] __asm__("s_082ae7c8");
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
    T *get() { return m_pT; }
    T *fresh()
    {
        if (!m_pT) {
            register int k __asm__("r11");
            __asm__ ("" : "=r" (k));
            fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0;
            __asm__ volatile ("" : : "r" (k));
        }
        return m_pT;
    }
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
    int pcr_valid __attribute__((may_alias));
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
    int PutB(NvTsObj *o) { return ctl->put_b(o); }
};

struct NvTsSrc : NvTsBase, NvTsHost {
    NvTsDemux *demux;
    char file[0x18];
    unsigned char pkt[0xbc];
    unsigned char *rp;
    int rlen;
    char q[0x4c];
    NvTsInfo i;
    NvTsTime t;
    int put_audio(const unsigned char *data, unsigned len, int id, int has_pts, long long pts, long long dts, int x, int flush) __asm__("FUN_080ea0a0");
};

int nv_file_read_at(void *f, unsigned long long pos, unsigned char *buf, unsigned long long size, unsigned long long *len) __asm__("FUN_0819cd00");
int nv_bq_get(void *q, NvPtr<NvTsObj> *out) __asm__("FUN_08106bc0");
int nv_ts_ready(NvTsSrc *s) __asm__("FUN_080f7780");
int nv_ts_done(NvTsSrc *s, int r) __asm__("FUN_080ea5c0");
int nv_ts_check_hdr(NvTsSrc *s, const unsigned char *p) __asm__("FUN_080e9b40");

int NvTsSrc:: put_audio(const unsigned char *data, unsigned len, int id, int has_pts, long long pts, long long dts, int x, int flush)
{
    register int z __asm__("r0");
    if (!i.pcr_valid || nv_ts_ready(this) != 1)
        return nv_ts_done(this, 0);
    if (i.type == 0xff)
        i.type = id;
    __asm__ volatile ("" : "=r" (z));
    if (id != i.type || !i.pcr_valid)
        return nv_ts_done(this, 0);
    __asm__ ("" : : "r" (z));
    int r;
    NvTsObj *o = i.ob.m_pT;
    if (o && (flush || o->len + len > 0xfff)) {
        r = PutB(i.ob.get());
        if (r == (int)0x80000012)
            return nv_ts_done(this, r);
        if (NV_FAILED(r)) {
            i.ob.Release();
            return nv_ts_done(this, r);
        }
        i.ob.Release();
    }
    if (!i.ob.get()) {
        r = nv_bq_get(q, &i.ob);
        if (r < 0)
            return nv_ts_done(this, r);
        i.ob.fresh()->len = 0;
    }
    memcpy(i.ob->data + i.ob->len, data, len);
    i.ob->len += len;
    if (has_pts)
        i.ob->pts = pts - (i.pcr - t.cur);
    return nv_ts_done(this, 3);
}
