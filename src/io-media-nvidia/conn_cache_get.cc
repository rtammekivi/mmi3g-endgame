/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cg_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cg_gthr_##x()
#include <vector>

struct cg_lock {
    int d[2];
    cg_lock(void *m);
    ~cg_lock();
};
__asm__(".set _ZN7cg_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7cg_lockD1Ev, FUN_08165740");

struct cg_v0 {
};
struct cg_ref {
    virtual int AddRef();
    virtual int Release();
};

struct cg_sock : virtual cg_v0, virtual cg_ref {
    virtual void m0();
    virtual void m1();
    virtual int Open(int, int, int);
    virtual int Close();
    virtual void m4();
    virtual void m5();
    virtual int Connect(unsigned short port, unsigned addr, int);
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual int SetNoDelay(int);
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual int SetReuse(int);
};

struct cg_ent {
    cg_sock *p;
    unsigned addr;
    int open;
    int v;
    cg_ent() : p(0), addr(0), open(1), v(0) {}
    int Take()
    {
        if (open == 0)
            return 0x8000000a;
        open = 0;
        return 0;
    }
};

typedef std::vector<cg_ent> cg_vec;
template<> void cg_vec::_M_insert_aux(cg_vec::iterator, const cg_ent &);
__asm__(".set _ZNSt6vectorI6cg_entSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_08275560");

struct cg_cache {
    void *vt;
    cg_vec v;
    char lock[8];
    unsigned short port;
};

extern const char cg_assert_msg[] __asm__("s_082c1418");
extern const char cg_file[] __asm__("s_082c1434");
void cg_assert_fail(const char *msg, const char *file, int line) __asm__("FUN_08275ce0");
int cg_purge(cg_cache *c) __asm__("FUN_08274880");
int cg_create(cg_sock **p) __asm__("FUN_0816fe80");

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

#define CG_ASSERT_SUCCEEDED(x, line)                              \
    if (NV_FAILED(x)) {                                           \
        cg_assert_fail(cg_assert_msg, cg_file, line);          \
        volatile int cg_crash = *(volatile int *)0;               \
        cg_crash;                                                 \
    }

int cg_get(cg_cache *c, unsigned addr, cg_sock **out) __asm__("FUN_08274920");
int cg_get(cg_cache *const c, const unsigned addr, cg_sock **out)
{
    int hr;
    cg_lock g(c->lock);
    *out = 0;
    cg_purge(c);
    for (unsigned i = 0; i < c->v.size(); i++) {
        if (c->v[i].addr == addr && c->v[i].open != 0) {
            c->v[i].open = 0;
            *out = (*(cg_ent *volatile *)&c->v)[i].p;
            return 0;
        }
    }
    cg_ent e;
    hr = cg_create(&e.p);
    if (NV_SUCCEEDED(hr) && e.p != 0) {
        hr = e.p->Open(1, 2, 0);
        if (NV_SUCCEEDED(hr)) {
            e.addr = addr;
            CG_ASSERT_SUCCEEDED(e.p->SetReuse(1), 0x9e);
            hr = e.p->Connect(c->port, addr, 2);
            if (NV_SUCCEEDED(hr)) {
                CG_ASSERT_SUCCEEDED(e.p->SetNoDelay(1), 0xa1);
                e.Take();
                c->v.push_back(e);
                *out = e.p;
                return hr;
            }
        }
        e.p->Close();
    }
    if (e.p)
        e.p->Release();
    return hr;
}
