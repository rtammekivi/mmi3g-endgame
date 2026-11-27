/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct dvi8_e8 {
    unsigned a, b;
};

typedef std::vector<dvi8_e8> dvi8_v8;

template<> dvi8_e8 *std::__uninitialized_copy_aux<dvi8_v8::const_iterator, dvi8_e8 *>(dvi8_v8::const_iterator, dvi8_v8::const_iterator, dvi8_e8 *, __false_type) __attribute__((nothrow));
template<> dvi8_v8 &dvi8_v8::operator=(const dvi8_v8 &x);

struct dvi8_item {
    unsigned a;
    dvi8_v8 v;
};

typedef std::vector<dvi8_item> dvi8_vitem;
typedef __gnu_cxx::__normal_iterator<dvi8_item *, dvi8_vitem> dvi8_it;

template<> dvi8_it std::__uninitialized_copy_aux<dvi8_it, dvi8_it>(dvi8_it, dvi8_it, dvi8_it, __false_type);

template void dvi8_vitem::_M_insert_aux(dvi8_it pos, const dvi8_item &x);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK7dvi8_e8St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c60e0\n"
        ".set _ZNSt6vectorI7dvi8_e8SaIS0_EEaSERKS2_, FUN_081ccd00\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvi8_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cb420\n"
        ".global FUN_081c6120\n.set FUN_081c6120, _ZNSt6vectorI9dvi8_itemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
