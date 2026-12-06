/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 _ZN8DspMixerC1EPv=0x08144ac0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

extern "C" int atexit(void (*fn)(void));

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_tcf(void) __asm__("FUN_080a53a0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_cdda_io[] __asm__("s_082a5fb0");
extern const char s_create_failed[] __asm__("s_082a5fd8");
extern const char s_load_failed[] __asm__("s_082a5ff8");

void *dsp_boot_instance() __asm__("FUN_081433c0");
void *cd_dev_get(void) __asm__("FUN_080abf20");
int cd_dev_x8(void *d) __asm__("FUN_080ac0c0");

__asm__(".set _ZN8DspMixer4loadEv, FUN_08144c00");

struct CNvMutex {
    int d[2];
};

struct DspMixer {
    DspMixer(void *p);
    int load();
    int ready;
    CNvMutex mutex;
    int dev;
    int client;
};

struct nv_closer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int lock(int h, int mode);
};

struct nv_guard {
    nv_closer *owner;
    int mode;
    int h;
    nv_guard(nv_closer *o, int hh, int m) : owner(o), mode(9), h(hh)
    {
        if (owner && h != -1)
            owner->lock(h, m);
    }
    ~nv_guard()
    {
        if (owner && h != -1)
            owner->lock(h, mode);
    }
};

struct nv_handle {
    char pad[52];
    nv_closer *owner;
    int h;
};

struct nv_obj {
    virtual int start();
    virtual int stop();
    void *x4;
    DspMixer *x8;
    char pad[52];
    nv_handle m;
};
__asm__(".global FUN_080a3b40\n.set FUN_080a3b40, _ZN6nv_obj5startEv");

int nv_obj::start()
{
    nv_guard g(m.owner, m.h, 0);

    if (__builtin_expect(x8 != 0, 0))
        return 0x8000000a;
    x4 = dsp_boot_instance();
    if (__builtin_expect(!x4, 0))
        return 0x8000000a;
    void *d = cd_dev_get();
    if (d) {
        const int &a = cd_dev_x8(d);
        nv_trace_print(nv_trace_get(), 3, s_cdda_io, a);
    }
    x8 = new (std::nothrow) DspMixer(x4);
    if (!x8) {
        nv_trace_print(nv_trace_get(), 1, s_create_failed);
        stop();
        return 0x80000010;
    }
    int r = x8->load();
    if (__builtin_expect(r < 0, 1)) {
        nv_trace_print(nv_trace_get(), 1, s_load_failed);
        stop();
        return r;
    }
    return 0;
}
