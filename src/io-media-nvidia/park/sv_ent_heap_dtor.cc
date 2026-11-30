/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN6sv_entD1Ev=FUN_081787a0 -lsda=FUN_081787a0=d_0837c8b1 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int svd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) svd_gthr_##x()
#include <string>
#include <algorithm>

struct svu_str {
    std::string s;
    svu_str(const svu_str &o, int n = -1);
};

__asm__(".set _ZN7svu_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618");

struct sv_ent {
    svu_str s;
    int v;
};

struct sv_less {
    bool operator()(const sv_ent &a, const sv_ent &b) const;
};

namespace std {
template void make_heap<sv_ent *, sv_less>(sv_ent *, sv_ent *, sv_less);
}
