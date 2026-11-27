/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct dvud_e8a {
    unsigned a, b;
};

struct dvud_e8b {
    unsigned a, b;
};

typedef __gnu_cxx::__normal_iterator<dvud_e8a *, std::vector<dvud_e8a> > dvud_ita;
typedef __gnu_cxx::__normal_iterator<const dvud_e8b *, std::vector<dvud_e8b> > dvud_itb;

template dvud_ita std::__uninitialized_copy_aux<dvud_ita, dvud_ita>(dvud_ita, dvud_ita, dvud_ita, __false_type);
template dvud_e8b *std::__uninitialized_copy_aux<dvud_itb, dvud_e8b *>(dvud_itb, dvud_itb, dvud_e8b *, __false_type);

__asm__(".global FUN_081c9800\n.set FUN_081c9800, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dvud_e8aSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c9840\n.set FUN_081c9840, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvud_e8bSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type");
