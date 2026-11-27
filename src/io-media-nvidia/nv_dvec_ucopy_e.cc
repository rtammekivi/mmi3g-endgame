/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct dvue_e24 {
    unsigned a, b, c, d, e, f;
};

typedef __gnu_cxx::__normal_iterator<dvue_e24 *, std::vector<dvue_e24> > dvue_it;

template dvue_it std::__uninitialized_copy_aux<dvue_it, dvue_it>(dvue_it, dvue_it, dvue_it, __false_type);

__asm__(".global FUN_081c9ee0\n.set FUN_081c9ee0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dvue_e24St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
