/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dvis_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dvis_gthr_##x()
#include <vector>
#include <string>

struct dvis_str {
    std::string s;
    dvis_str(const dvis_str &o, int n = -1);
    dvis_str &operator=(const dvis_str &o);
};

struct dvis_item {
    unsigned char lang[4];
    dvis_str name;
};

struct dvis_item2 {
    unsigned char lang[4];
    dvis_str name;
    dvis_str text;
};

typedef std::vector<dvis_item> dvis_vitem;
typedef std::vector<dvis_item2> dvis_vitem2;
typedef __gnu_cxx::__normal_iterator<dvis_item *, dvis_vitem> dvis_it;
typedef __gnu_cxx::__normal_iterator<dvis_item2 *, dvis_vitem2> dvis_it2;

template<> dvis_it std::__uninitialized_copy_aux<dvis_it, dvis_it>(dvis_it, dvis_it, dvis_it, __false_type);
template<> dvis_it2 std::__uninitialized_copy_aux<dvis_it2, dvis_it2>(dvis_it2, dvis_it2, dvis_it2, __false_type);

template void dvis_vitem::_M_insert_aux(dvis_it pos, const dvis_item &x);
template void dvis_vitem2::_M_insert_aux(dvis_it2 pos, const dvis_item2 &x);

__asm__(".set _ZN8dvis_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZN8dvis_straSERKS_, FUN_080ba480\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvis_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cbb00\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvis_item2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cbd40\n"
        ".global FUN_081c7960\n.set FUN_081c7960, _ZNSt6vectorI9dvis_itemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_081c8000\n.set FUN_081c8000, _ZNSt6vectorI10dvis_item2SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
