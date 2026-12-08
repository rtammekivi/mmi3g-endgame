/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSsC1ERKSs=0x080451c8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ho_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ho_gthr_##x()
#include <string>

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void h264dec_trace_tcf(void) __asm__("FUN_080d6240");
void media_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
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
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf((char *)_Znaj(0x2000)) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(h264dec_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline nv_trace *nv_trace_get2(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(h264dec_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_switching[] __asm__("s_082ab61c");
extern const char s_close_failed[] __asm__("s_082ab630");
extern const char s_open_failed[] __asm__("s_082ab658");

struct NvMedia;
struct NvMediaVt {
    void *v[17];
    int (*attach)(NvMedia *m, int a);
    int (*detach)(NvMedia *m);
};

struct NvMediaPriv {
    std::string name;
    std::string codec;
};

struct NvMedia {
    NvMediaVt *vt;
    char pad[0x97c - 4];
    NvMediaPriv priv;
    int Attach(int a) { return vt->attach(this, a); }
    int Detach() { return vt->detach(this); }
};

static inline bool NV_FAILED(int r) { return r < 0; }

int nv_vid_get28(NvMedia *v) __asm__("FUN_080dd920");

int media_set_codec(NvMedia *m, const char *name) __asm__("FUN_080d5ac0");
int media_set_codec(NvMedia *const m, const char *name)
{
    media_trace_nop(nv_trace_get(), 3, s_switching, m->priv.name.c_str(), name);
    std::string old(m->priv.codec);
    int a = nv_vid_get28(m);
    int r = m->Detach();
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get2(), 1, s_close_failed, m->priv.name.c_str(), old.c_str(), name);
        return r;
    }
    m->priv.codec = name;
    r = m->Attach(a);
    if (NV_FAILED(r)) {
        nv_trace_print(nv_trace_get2(), 1, s_open_failed, m->priv.name.c_str(), name, old.c_str());
        return r;
    }
    return 0;
}
