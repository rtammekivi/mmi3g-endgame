/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dvip_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dvip_gthr_##x()
#include <vector>
#include <string>

struct dvip_str {
    std::string s;
    dvip_str(const dvip_str &o, int n = -1);
    dvip_str &operator=(const dvip_str &o);
};

struct dvip_pair {
    dvip_str a;
    dvip_str b;
};

typedef std::vector<dvip_pair> dvip_vpair;
typedef __gnu_cxx::__normal_iterator<dvip_pair *, dvip_vpair> dvip_it;

template<> dvip_it std::__uninitialized_copy_aux<dvip_it, dvip_it>(dvip_it, dvip_it, dvip_it, __false_type);

template void dvip_vpair::_M_insert_aux(dvip_it pos, const dvip_pair &x);

__asm__(".set _ZN8dvip_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZN8dvip_straSERKS_, FUN_080ba480\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvip_pairSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cb660\n"
        ".global FUN_081c67e0\n.set FUN_081c67e0, _ZNSt6vectorI9dvip_pairSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
