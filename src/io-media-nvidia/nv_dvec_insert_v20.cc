/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct dvi20_e8 {
    unsigned a, b, c, d, e;
};

typedef std::vector<dvi20_e8> dvi20_v8;

template<> dvi20_e8 *std::__uninitialized_copy_aux<dvi20_v8::const_iterator, dvi20_e8 *>(dvi20_v8::const_iterator, dvi20_v8::const_iterator, dvi20_e8 *, __false_type) __attribute__((nothrow));
template<> dvi20_v8 &dvi20_v8::operator=(const dvi20_v8 &x);

struct dvi20_item {
    unsigned a, b, c, d, e;
    dvi20_v8 v;
};

typedef std::vector<dvi20_item> dvi20_vitem;
typedef __gnu_cxx::__normal_iterator<dvi20_item *, dvi20_vitem> dvi20_it;

template<> dvi20_it std::__uninitialized_copy_aux<dvi20_it, dvi20_it>(dvi20_it, dvi20_it, dvi20_it, __false_type);

template void dvi20_vitem::_M_insert_aux(dvi20_it pos, const dvi20_item &x);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvi20_e8St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c90c0\n"
        ".set _ZNSt6vectorI8dvi20_e8SaIS0_EEaSERKS2_, FUN_081cce40\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvi20_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cc1e0\n"
        ".global FUN_081c9120\n.set FUN_081c9120, _ZNSt6vectorI10dvi20_itemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
