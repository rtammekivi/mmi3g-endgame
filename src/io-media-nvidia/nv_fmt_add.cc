/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs4_Rep20_S_empty_rep_storageE=0x083805e8 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSsC1ERKSs=0x080451c8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <vector>

struct T12 {
    std::string s;
    int a;
    int b;
};
typedef std::vector<T12> V12;
__asm__(".set _ZNSt6vectorI3T12SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_080c4840");
template<> void V12::_M_insert_aux(V12::iterator pos, const T12 &x);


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
void nv_fmt_trace_tcf(void) __asm__("FUN_080c2320");
extern const char s_dup_format[] __asm__("s_082a882c");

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
        atexit(nv_fmt_trace_tcf);
    }
    return &nv_trace_obj;
}

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct nv_fmt_obj {
    char pad[0x388];
    V12 list;
    char mutex[8];
    int Add(const char *name, int id, int b);
};

int nv_fmt_obj::Add(const char *name, int id, int b)
{
    fpm_lock l(mutex);
    for (unsigned i = 0; i < list.size(); i++) {
        if (list[i].a == id) {
            nv_trace_print(nv_trace_get(), 1, s_dup_format, id);
            return 0x8000000a;
        }
    }
    T12 t;
    t.s = name;
    t.a = id;
    t.b = b;
    list.push_back(t);
    return 0;
}
__asm__(".global FUN_080c1c00\n.set FUN_080c1c00, _ZN10nv_fmt_obj3AddEPKcii");
