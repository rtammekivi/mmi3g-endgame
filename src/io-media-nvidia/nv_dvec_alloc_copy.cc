/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
#include <vector>

struct dvac_e8a {
    unsigned a, b;
};

struct dvac_e20 {
    unsigned a, b, c, d, e;
};

struct dvac_e8b {
    unsigned a, b;
};

typedef std::vector<dvac_e8a> dvac_v8a;
typedef std::vector<dvac_e20> dvac_v20;
typedef std::vector<dvac_e8b> dvac_v8b;

template<> dvac_e8a *std::__uninitialized_copy_aux<dvac_v8a::const_iterator, dvac_e8a *>(dvac_v8a::const_iterator, dvac_v8a::const_iterator, dvac_e8a *, __false_type) __attribute__((nothrow));
template<> dvac_e20 *std::__uninitialized_copy_aux<dvac_v20::const_iterator, dvac_e20 *>(dvac_v20::const_iterator, dvac_v20::const_iterator, dvac_e20 *, __false_type) __attribute__((nothrow));
template<> dvac_e8b *std::__uninitialized_copy_aux<dvac_v8b::const_iterator, dvac_e8b *>(dvac_v8b::const_iterator, dvac_v8b::const_iterator, dvac_e8b *, __false_type) __attribute__((nothrow));

template dvac_e8a *dvac_v8a::_M_allocate_and_copy<dvac_v8a::const_iterator>(size_type, dvac_v8a::const_iterator, dvac_v8a::const_iterator);
template dvac_e20 *dvac_v20::_M_allocate_and_copy<dvac_v20::const_iterator>(size_type, dvac_v20::const_iterator, dvac_v20::const_iterator);
template dvac_e8b *dvac_v8b::_M_allocate_and_copy<dvac_v8b::const_iterator>(size_type, dvac_v8b::const_iterator, dvac_v8b::const_iterator);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvac_e8aSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c60e0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvac_e20St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c90c0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvac_e8bSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c9840\n"
        ".global FUN_081cd2a0\n.set FUN_081cd2a0, _ZNSt6vectorI8dvac_e8aSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_\n"
        ".global FUN_081cd300\n.set FUN_081cd300, _ZNSt6vectorI8dvac_e20SaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_\n"
        ".global FUN_081cd360\n.set FUN_081cd360, _ZNSt6vectorI8dvac_e8bSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_");
