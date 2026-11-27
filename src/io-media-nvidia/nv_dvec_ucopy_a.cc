/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <vector>

struct dvua_region {
    unsigned char cc[4];
    unsigned a, b, c;
};

struct dvua_e12 {
    unsigned a, b, c;
};

typedef __gnu_cxx::__normal_iterator<dvua_region *, std::vector<dvua_region> > dvua_it16;
typedef __gnu_cxx::__normal_iterator<dvua_e12 *, std::vector<dvua_e12> > dvua_it12;

template dvua_it16 std::__uninitialized_copy_aux<dvua_it16, dvua_it16>(dvua_it16, dvua_it16, dvua_it16, __false_type);
template dvua_it12 std::__uninitialized_copy_aux<dvua_it12, dvua_it12>(dvua_it12, dvua_it12, dvua_it12, __false_type);

__asm__(".global FUN_081c6760\n.set FUN_081c6760, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11dvua_regionSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c67a0\n.set FUN_081c67a0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dvua_e12St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
