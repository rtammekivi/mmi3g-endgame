/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memmove=0x080450d8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

template<> std::vector<unsigned char> &std::vector<unsigned char>::operator=(const std::vector<unsigned char> &x);

struct dviu_item {
    unsigned a, b, c;
    std::vector<unsigned char> v;
};

typedef std::vector<dviu_item> dviu_vitem;
typedef __gnu_cxx::__normal_iterator<dviu_item *, dviu_vitem> dviu_it;

template<> dviu_it std::__uninitialized_copy_aux<dviu_it, dviu_it>(dviu_it, dviu_it, dviu_it, __false_type);

template void dviu_vitem::_M_insert_aux(dviu_it pos, const dviu_item &x);

__asm__(".set _ZNSt6vectorIhSaIhEEaSERKS1_, FUN_081cca40\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dviu_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cc660\n"
        ".global FUN_081c9f40\n.set FUN_081c9f40, _ZNSt6vectorI9dviu_itemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
