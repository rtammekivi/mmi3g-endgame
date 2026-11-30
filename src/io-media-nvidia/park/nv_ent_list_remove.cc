/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int pf_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) pf_gthr_##x()
#include <vector>

struct pf_lock {
    int d[2];
    pf_lock(void *m);
    ~pf_lock();
};
__asm__(".set _ZN7pf_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7pf_lockD1Ev, FUN_08165740");

struct pf_v0 {
};
struct pf_ref {
    virtual int AddRef();
    virtual int Release();
};

struct pf_obj : virtual pf_v0, virtual pf_ref {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual int Close();
};

struct pf_ent {
    pf_obj *p;
    unsigned a;
    int flag;
    int b;
};

typedef std::vector<pf_ent> pf_vec;
template<> pf_vec::iterator pf_vec::erase(pf_vec::iterator);
__asm__(".set _ZNSt6vectorI6pf_entSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EE, FUN_08275500");

struct pf_list {
    void *vt;
    pf_vec v;
    char lock[8];
};

int pf_remove(pf_list *l, pf_obj *p) __asm__("FUN_08274cc0");
int pf_remove(pf_list *l, pf_obj *p)
{
    pf_lock g(l->lock);
    for (unsigned i = 0; i < l->v.size(); i++) {
        if (l->v[i].p == p) {
            l->v[i].p->Close();
            l->v[i].p->Release();
            l->v.erase(l->v.begin() + i);
            return 0;
        }
    }
    return 0x8000000a;
}
