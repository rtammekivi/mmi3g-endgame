/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ha_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ha_gthr_##x()
#include <vector>
#include <string>

struct ha_str {
    std::string s;
    ha_str(const ha_str &o, int n = -1);
    ha_str &operator=(const ha_str &o);
};

struct ha_item {
    unsigned a;
    ha_str name;
};

typedef __gnu_cxx::__normal_iterator<const ha_item *, std::vector<ha_item> > ha_it;
typedef __gnu_cxx::__normal_iterator<const ha_str *, std::vector<ha_str> > ha_its;

template<> ha_item *std::__uninitialized_copy_aux<ha_it, ha_item *>(ha_it, ha_it, ha_item *, __false_type);
template<> ha_str *std::__uninitialized_copy_aux<ha_its, ha_str *>(ha_its, ha_its, ha_str *, __false_type);
template<> template<> ha_item *std::vector<ha_item>::_M_allocate_and_copy<ha_it>(size_type, ha_it, ha_it);
template<> template<> ha_str *std::vector<ha_str>::_M_allocate_and_copy<ha_its>(size_type, ha_its, ha_its);

template std::vector<ha_item>::iterator std::vector<ha_item>::erase(iterator, iterator);
template std::vector<ha_item> &std::vector<ha_item>::operator=(const std::vector<ha_item> &);
template std::vector<ha_str> &std::vector<ha_str>::operator=(const std::vector<ha_str> &);

__asm__(".set _ZN6ha_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZN6ha_straSERKS_, FUN_080ba480\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK7ha_itemSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_082457c0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK6ha_strSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_08245a00\n"
        ".set _ZNSt6vectorI7ha_itemSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_08245fa0\n"
        ".set _ZNSt6vectorI6ha_strSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_082460e0\n"
        ".global FUN_08244dc0\n.set FUN_08244dc0, _ZNSt6vectorI7ha_itemSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_08244fc0\n.set FUN_08244fc0, _ZNSt6vectorI7ha_itemSaIS0_EEaSERKS2_\n"
        ".global FUN_082453c0\n.set FUN_082453c0, _ZNSt6vectorI6ha_strSaIS0_EEaSERKS2_");
