/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct dvuc_e20a {
    unsigned a, b, c, d, e;
};

struct dvuc_e20b {
    unsigned a, b, c, d, e;
};

typedef __gnu_cxx::__normal_iterator<dvuc_e20a *, std::vector<dvuc_e20a> > dvuc_ita;
typedef __gnu_cxx::__normal_iterator<const dvuc_e20b *, std::vector<dvuc_e20b> > dvuc_itb;

template dvuc_ita std::__uninitialized_copy_aux<dvuc_ita, dvuc_ita>(dvuc_ita, dvuc_ita, dvuc_ita, __false_type);
template dvuc_e20b *std::__uninitialized_copy_aux<dvuc_itb, dvuc_e20b *>(dvuc_itb, dvuc_itb, dvuc_e20b *, __false_type);

__asm__(".global FUN_081c9060\n.set FUN_081c9060, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvuc_e20aSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c90c0\n.set FUN_081c90c0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK9dvuc_e20bSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type");
