/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs4_Rep11_S_terminalE=0x08380540 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 strcpy=0x08044fb8 _Znaj=0x08044fdc atexit=0x08045b1c */
#include <pthread.h>
#pragma weak pthread_create
static inline int st_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) st_gthr_##x()
#include <string>
#include <vector>
#include <string.h>
#include <stdlib.h>

extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_spy_trace_tcf(void) __asm__("FUN_0816cb40");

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
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_spy_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_too_many_threads[] __asm__("s_082b5bdc");
extern const char s_name_too_long[] __asm__("s_082b5c24");

struct INvDiagnostics {
    struct ThreadInfo {
        std::string name;
        int id;
        int prio;
    };
    virtual int d0();
    virtual int d1();
    virtual int d2();
    virtual int d3();
    virtual int d4();
    virtual int d5();
    virtual int d6();
    virtual int d7();
    virtual int GetThreadInfo(std::vector<ThreadInfo> &v);
};

INvDiagnostics *nv_diagnostics() __asm__("FUN_080bde80");

struct NvSpyThreadEnt {
    int id;
    int prio;
    char name[64];
};

struct NvSpyHandler {
    union {
        char x0[0xc4];
        struct { char y[0xc4]; int err; NvSpyThreadEnt t[32]; };
    };
};

bool nv_spy_thread_info(NvSpyHandler *const s) __asm__("FUN_0816abe0");
bool nv_spy_thread_info(NvSpyHandler *const s)
{
    INvDiagnostics *d = nv_diagnostics();
    std::vector<INvDiagnostics::ThreadInfo> v;
    d->GetThreadInfo(v);
    if (v.size() > 31) {
        nv_trace_print(nv_trace_get(), 1, s_too_many_threads);
        s->err = 0x8000000a;
        return true;
    }
    for (unsigned i = 0; i < v.size(); i++) {
        s->t[i].id = v[i].id;
        s->t[i].prio = v[i].prio;
        if (v[i].name.length() > 63)
            nv_trace_print(nv_trace_get(), 1, s_name_too_long);
        strcpy(s->t[i].name, v[i].name.c_str());
    }
    s->err = 0;
    return true;
}
