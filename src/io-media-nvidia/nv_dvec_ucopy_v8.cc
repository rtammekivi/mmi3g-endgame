/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct dvv8_e8 {
    unsigned a, b;
};

typedef std::vector<dvv8_e8> dvv8_v8;

template<> dvv8_e8 *std::__uninitialized_copy_aux<dvv8_v8::const_iterator, dvv8_e8 *>(dvv8_v8::const_iterator, dvv8_v8::const_iterator, dvv8_e8 *, __false_type) __attribute__((nothrow));

struct dvv8_item {
    unsigned a;
    dvv8_v8 v;
};

typedef __gnu_cxx::__normal_iterator<dvv8_item *, std::vector<dvv8_item> > dvv8_it;

template dvv8_it std::__uninitialized_copy_aux<dvv8_it, dvv8_it>(dvv8_it, dvv8_it, dvv8_it, __false_type);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK7dvv8_e8St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c60e0\n"
        ".global FUN_081cb420\n.set FUN_081cb420, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvv8_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
