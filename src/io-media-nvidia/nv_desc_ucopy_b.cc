/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct NvDescUbLang {
    unsigned code;
    unsigned type;
    char lang[4];
};

struct NvDescUbPairA {
    unsigned a;
    unsigned b;
};

struct NvDescUbPairB {
    unsigned a;
    unsigned b;
};

struct NvDescUbPairC {
    unsigned a;
    unsigned b;
};

typedef __gnu_cxx::__normal_iterator<NvDescUbLang *, std::vector<NvDescUbLang> > ft_ub_iter_l;
typedef __gnu_cxx::__normal_iterator<NvDescUbPairA *, std::vector<NvDescUbPairA> > ft_ub_iter_a;
typedef __gnu_cxx::__normal_iterator<NvDescUbPairB *, std::vector<NvDescUbPairB> > ft_ub_iter_b;
typedef __gnu_cxx::__normal_iterator<NvDescUbPairC *, std::vector<NvDescUbPairC> > ft_ub_iter_c;

template ft_ub_iter_l std::__uninitialized_copy_aux<ft_ub_iter_l, ft_ub_iter_l>(ft_ub_iter_l, ft_ub_iter_l, ft_ub_iter_l, __false_type);
template ft_ub_iter_a std::__uninitialized_copy_aux<ft_ub_iter_a, ft_ub_iter_a>(ft_ub_iter_a, ft_ub_iter_a, ft_ub_iter_a, __false_type);
template ft_ub_iter_b std::__uninitialized_copy_aux<ft_ub_iter_b, ft_ub_iter_b>(ft_ub_iter_b, ft_ub_iter_b, ft_ub_iter_b, __false_type);
template ft_ub_iter_c std::__uninitialized_copy_aux<ft_ub_iter_c, ft_ub_iter_c>(ft_ub_iter_c, ft_ub_iter_c, ft_ub_iter_c, __false_type);

__asm__(".global FUN_081c6020\n"
        ".set FUN_081c6020, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP12NvDescUbLangSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c6060\n"
        ".set FUN_081c6060, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13NvDescUbPairASt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c60a0\n"
        ".set FUN_081c60a0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13NvDescUbPairBSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c60e0\n"
        ".set FUN_081c60e0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13NvDescUbPairCSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
