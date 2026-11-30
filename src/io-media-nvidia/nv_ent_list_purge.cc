/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int pp_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) pp_gthr_##x()
#include <vector>

struct pp_v0 {
};
struct pp_ref {
    virtual int AddRef();
    virtual int Release();
};

struct pp_obj : virtual pp_v0, virtual pp_ref {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual int Close();
};

struct pp_ent {
    pp_obj *p;
    unsigned a;
    int flag;
    int b;
};

typedef std::vector<pp_ent> pp_vec;
template<> pp_vec::iterator pp_vec::erase(pp_vec::iterator);
__asm__(".set _ZNSt6vectorI6pp_entSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EE, FUN_08275500");

struct pp_list {
    void *vt;
    pp_vec v;
    char lock[8];
};

int pp_purge(pp_list *l) __asm__("FUN_08274880");
int pp_purge(pp_list *l)
{
    for (pp_vec::iterator it = l->v.begin(); it != l->v.end();) {
        if (it->flag != 0 && it->b != 0) {
            it->p->Close();
            it->p->Release();
            it = l->v.erase(it);
        } else
            ++it;
    }
    return 0;
}
