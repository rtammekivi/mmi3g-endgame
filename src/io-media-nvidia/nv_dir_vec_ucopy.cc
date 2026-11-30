/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dvu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dvu_gthr_##x()
#include <vector>
#include <string>

struct dvu_str {
    std::string s;
    dvu_str(const dvu_str &o, int n = -1);
};

struct dvu_item {
    dvu_str name;
    unsigned v;
};

typedef __gnu_cxx::__normal_iterator<dvu_item *, std::vector<dvu_item> > dvu_it;

struct dvu_item2 {
    unsigned v;
    dvu_str name;
};

typedef __gnu_cxx::__normal_iterator<dvu_item2 *, std::vector<dvu_item2> > dvu_it2;

template dvu_it std::__uninitialized_copy_aux<dvu_it, dvu_it>(dvu_it, dvu_it, dvu_it, __false_type);
template dvu_it2 std::__uninitialized_copy_aux<dvu_it2, dvu_it2>(dvu_it2, dvu_it2, dvu_it2, __false_type);

__asm__(".set _ZN7dvu_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".global FUN_08230900\n.set FUN_08230900, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dvu_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_08230b40\n.set FUN_08230b40, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvu_item2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
