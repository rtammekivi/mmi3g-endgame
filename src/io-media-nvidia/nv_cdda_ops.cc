/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
int fprintf(void *f, const char *fmt, ...);
}

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_m_pt[] __asm__("s_082b0fc4");
extern const char s_assert[] __asm__("s_082b0ec4");
extern const char s_nvptr_h[] __asm__("s_082b0f14");
extern const char s_no_conf[] __asm__("s_082b10ec");
extern const char s_no_cfg[] __asm__("s_082b1114");

#define NV_STDERR ((void *)0x08380678)

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_cdda_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct NvCddaDev;
struct NvCddaDevVt {
    void *v[12];
    int (*f12)(NvCddaDev *d);
    void *v13[3];
    int (*get_conf)(NvCddaDev *d, void *conf);
};
struct NvCddaDev {
    NvCddaDevVt *vt;
    int F12() { return vt->f12(this); }
    int GetConf(void *conf) { return vt->get_conf(this, conf); }
};

struct NvCddaSink;
struct NvCddaSinkVt {
    void *v[2];
    void (*pos)(NvCddaSink *s, int track, long long rel, long long t);
    void (*f3)(NvCddaSink *s);
    void (*f4)(NvCddaSink *s);
};
struct NvCddaSink {
    NvCddaSinkVt *vt;
};

struct NvCddaReq {
    char pad[20];
    long long t;
};

struct NvTocIt {
    long long *p;
    explicit NvTocIt(long long *const &i) : p(i) {}
    long long &operator*() const { return *p; }
    NvTocIt &operator--() { --p; return *this; }
    int operator-(const NvTocIt &o) const { return p - o.p; }
};

struct NvTocVec {
    long long *s;
    long long *f;
    long long *e;
    NvTocIt begin() { return NvTocIt(s); }
    NvTocIt end() { return NvTocIt(f); }
    unsigned size() { return end() - begin(); }
};

struct NvToc {
    long long total;
    NvTocVec starts;
};

struct NvCdda {
    void *vt;
    char pad4[24];
    NvCddaSink *sink;
    char pad32[4];
    NvPtr<NvCddaDev> dev;
    char q[40];
    NvToc toc;
    char pad100[40];
    char conf[96];
    int open;
    int cur;
    long long start __attribute__((packed));
    void set_pos(long long t) __asm__("FUN_0810d780");
};

int nv_aq_configure(void *q, void *conf) __asm__("FUN_080e0620");
int nv_aq_put(void *q, NvCddaReq *r) __asm__("FUN_080e05a0");
void nv_aq_stop(void *q) __asm__("FUN_080e0560");

int nv_cdda_f16(NvCdda *c) __asm__("FUN_0810d3c0");
int nv_cdda_f16(NvCdda *c)
{
    return c->dev->F12();
}

void nv_cdda_f17(NvCdda *c) __asm__("FUN_0810d440");
void nv_cdda_f17(NvCdda *c)
{
    if (c->sink)
        c->sink->vt->f3(c->sink);
}

void nv_cdda_f18(NvCdda *c) __asm__("FUN_0810d480");
void nv_cdda_f18(NvCdda *c)
{
    if (c->sink)
        c->sink->vt->f4(c->sink);
}

int nv_cdda_f19(NvCdda *c) __asm__("FUN_0810d4c0");
int nv_cdda_f19(NvCdda *c)
{
    return 0;
}

int nv_cdda_put(NvCdda *c, NvCddaReq *r) __asm__("FUN_0810d4e0");
int nv_cdda_put(NvCdda *c, NvCddaReq *r)
{
    if (!c->open) {
        int hr = c->dev->GetConf(c->conf);
        if (__builtin_expect(NV_FAILED(hr), 1)) {
            nv_trace_print(nv_trace_get(), 1, s_no_conf);
            return hr;
        }
        hr = nv_aq_configure(c->q, c->conf);
        if (__builtin_expect(NV_FAILED(hr), 1)) {
            nv_trace_print(nv_trace_get(), 1, s_no_cfg);
            return hr;
        }
        c->open = 1;
    }
    if (r->t !=(long long)0x8000000000000000ULL)
        c->start = r->t;
    return nv_aq_put(c->q, r);
}

void nv_cdda_f21(NvCdda *c) __asm__("FUN_0810d6e0");
void nv_cdda_f21(NvCdda *c)
{
}

void nv_cdda_stop(NvCdda *c) __asm__("FUN_0810d700");
void nv_cdda_stop(NvCdda *c)
{
    if (c->open)
        nv_aq_stop(c->q);
}

void nv_cdda_f23(NvCdda *c) __asm__("FUN_0810d740");
void nv_cdda_f23(NvCdda *c)
{
    if (c->sink)
        c->sink->vt->f3(c->sink);
}

NvTocIt nv_cdda_upper_bound(NvTocIt b, NvTocIt e, const long long &t) __asm__("FUN_0810de60");

void NvCdda:: set_pos(long long t)
{
    long long *tot = &toc.total;
    if (*tot != 0 && t >= 0 && t <= *tot) {
        NvTocIt p = nv_cdda_upper_bound(toc.starts.begin(), toc.starts.end(), t);
        --p;
        cur = p - toc.starts.begin();
        if (sink)
            sink->vt->pos(sink, cur, t - *p, t);
    }
}
