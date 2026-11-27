/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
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
}

void nv_cdda_trace_tcf(void) __asm__("FUN_0810d980");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_bad_track[] __asm__("s_082b10d0");
extern const char s_not_cfg[] __asm__("s_082b113c");
extern const char s_no_start[] __asm__("s_082b11e8");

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

struct NvTocIt {
    long long *p;
    explicit NvTocIt(long long *const &i) : p(i) {}
    int operator-(const NvTocIt &o) const { return p - o.p; }
};

struct NvTocVec {
    long long *s;
    long long *f;
    long long *e;
    NvTocIt begin() { return NvTocIt(s); }
    NvTocIt end() { return NvTocIt(f); }
    unsigned size() const { return f - s; }
    long long &operator[](unsigned n) { return *(begin().p + n); }
};

struct NvToc {
    long long total;
    NvTocVec starts;
};

struct NvCdda {
    void *vt;
    char pad4[76];
    NvToc toc;
    char pad100[140];
    unsigned cur;
    int play_track(unsigned n) __asm__("FUN_0810c560");
    int seek(long long t, int flag) __asm__("FUN_0810cce0");
};

int NvCdda:: play_track(unsigned n)
{
    long long *tot = &toc.total;
    if (__builtin_expect(*tot == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_not_cfg);
        return 0x8000000a;
    }
    if (__builtin_expect(n >= toc.starts.size(), 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bad_track);
        return 0x8000000f;
    }
    cur = n;
    int hr = seek(toc.starts[n], 1);
    if (__builtin_expect(hr < 0, 1)) {
        nv_trace_print(nv_trace_get(), 1, s_no_start);
        return hr;
    }
    return 0;
}
