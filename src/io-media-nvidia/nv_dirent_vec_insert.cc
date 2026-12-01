/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dei_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dei_gthr_##x()
#include <vector>
#include <string>

struct dei_str {
    std::string s;
    dei_str(const dei_str &o, int n = -1);
    dei_str &operator=(const dei_str &o);
};

struct dei_item0 {
    dei_str name;
    unsigned v;
};

struct dei_item {
    unsigned v;
    dei_str name;
};

typedef std::vector<dei_item0> dei_vitem0;
typedef std::vector<dei_item> dei_vitem;
typedef __gnu_cxx::__normal_iterator<dei_item0 *, dei_vitem0> dei_it0;
typedef __gnu_cxx::__normal_iterator<dei_item *, dei_vitem> dei_it;

template<> dei_it0 std::__uninitialized_copy_aux<dei_it0, dei_it0>(dei_it0, dei_it0, dei_it0, __false_type);
template<> dei_it std::__uninitialized_copy_aux<dei_it, dei_it>(dei_it, dei_it, dei_it, __false_type);

template void dei_vitem0::_M_insert_aux(dei_it0 pos, const dei_item0 &x);
template void dei_vitem::_M_insert_aux(dei_it pos, const dei_item &x);

__asm__(".set _ZN7dei_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZN7dei_straSERKS_, FUN_080ba480\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dei_item0St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08230900\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dei_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08230b40\n"
        ".global FUN_0822fba0\n.set FUN_0822fba0, _ZNSt6vectorI9dei_item0SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_08230260\n.set FUN_08230260, _ZNSt6vectorI8dei_itemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
