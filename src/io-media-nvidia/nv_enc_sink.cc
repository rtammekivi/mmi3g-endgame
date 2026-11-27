/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7replaceEjjPKcj=0x080454ec _ZNSs4_Rep11_S_terminalE=0x08380540 _Znaj=0x08044fdc atexit=0x08045b1c */
struct NvStr {
    struct Rep {
        static const char terminal __asm__("_ZNSs4_Rep11_S_terminalE");
        unsigned len;
        unsigned cap;
        int ref;
        bool is_leaked() const { return ref < 0; }
        void set_leaked() { ref = -1; }
    };
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((reinterpret_cast<Rep *>(data()))[-1]); }
    void leak_hard() __asm__("_ZNSs12_M_leak_hardEv");
    NvStr &replace(unsigned pos, unsigned n1, const char *k, unsigned n2) __asm__("_ZNSs7replaceEjjPKcj");
    unsigned size() const { return rep()->len; }
    bool empty() const { return size() == 0; }
    void leak()
    {
        if (!rep()->is_leaked())
            leak_hard();
    }
    char *ibegin() const { return data(); }
    char *begin()
    {
        leak();
        return data();
    }
    char *end()
    {
        leak();
        return data() + size();
    }
    const char *c_str() const
    {
        unsigned n = size();
        data()[n] = Rep::terminal;
        return data();
    }
    NvStr &replace(char *i1, char *i2, const char *k1, const char *k2)
    {
        return replace(i1 - ibegin(), i2 - i1, k1, k2 - k1);
    }
    char *erase(char *first, char *last)
    {
        unsigned i = first - ibegin();
        replace(first, last, data(), data());
        rep()->set_leaked();
        return ibegin() + i;
    }
};

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

void nvcap_trace_tcf(void) __asm__("FUN_080cee80");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline struct nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nvcap_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const char s_open_failed[] __asm__("s_082a997c");
extern const char s_start_failed[] __asm__("s_082a99a8");

struct NvSink {
    virtual int F0() = 0;
    virtual int F1() = 0;
    virtual int F2() = 0;
    virtual int F3() = 0;
    virtual int F4() = 0;
    virtual void F5() = 0;
    virtual void F6() = 0;
};

struct NvCapBuf {
    char pad[20];
    long long pts;
};

struct NvCap;
struct NvCapVt {
    void *v[7];
    int (*write)(NvCap *c, const char *s, int x);
    void *v8;
    int (*commit)(NvCap *c);
};
struct NvCap {
    NvCapVt *vt;
    char pad4[20];
    char *x24;
    long long pts;
    char pad36[16];
    NvSink *sink;
    char pad56[4];
    char dev[12];
    char enc[40];
    char cfg[0xbc + 20 - 112];
    int started;
    NvStr str;
    int xd8;
};

int nv_dev_open(void *dev, void *cfg) __asm__("FUN_08105c20");
int nv_enc_start(void *enc, void *cfg) __asm__("FUN_080e0620");
int nv_enc_write(void *enc, NvCapBuf *b) __asm__("FUN_080e05a0");

int nvcap_f3(NvCap *c) __asm__("FUN_080ce9a0");
int nvcap_f3(NvCap *c)
{
    return c->sink->F3();
}

void nvcap_flush(NvCap *c) __asm__("FUN_080ce9c0");
void nvcap_flush(NvCap *c)
{
    if (!c->str.empty()) {
        c->x24 = 0;
        int r = c->vt->write(c, c->str.c_str(), c->xd8);
        c->str.erase(c->str.begin(), c->str.end());
        if (NV_SUCCEEDED(r) && NV_SUCCEEDED(r = c->vt->commit(c))) {
            c->sink->F5();
            return;
        }
    }
    c->sink->F6();
}

int nvcap_zero(NvCap *c) __asm__("FUN_080ceae0");
int nvcap_zero(NvCap *c)
{
    return 0;
}

int nvcap_write(NvCap *c, NvCapBuf *b) __asm__("FUN_080ceb00");
int nvcap_write(NvCap *c, NvCapBuf *b)
{
    if (!c->started) {
        int r = nv_dev_open(c->dev, c->cfg);
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_open_failed);
            return r;
        }
        r = nv_enc_start(c->enc, c->cfg);
        if (NV_FAILED(r)) {
            nv_trace_print(nv_trace_get(), 1, s_start_failed);
            return r;
        }
        c->started = 1;
    }
    long long pts = b->pts;
    if (pts != (long long)0x8000000000000000ULL)
        c->pts = pts;
    return nv_enc_write(c->enc, b);
}

void nvcap_nop(NvCap *c) __asm__("FUN_080ceca0");
void nvcap_nop(NvCap *c)
{
}

