/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memcpy=0x0804524c */
#include <vector>

struct dvub_content {
    unsigned char n1, n2, u1, u2;
};

struct dvub_rating {
    unsigned country, rating;
};

struct dvub_e28 {
    unsigned a, b, c, d, e, f, g;
};

struct dvub_subtitle {
    unsigned char lang[4];
    unsigned type, comp_page, anc_page;
};

typedef __gnu_cxx::__normal_iterator<dvub_content *, std::vector<dvub_content> > dvub_it4;
typedef __gnu_cxx::__normal_iterator<dvub_rating *, std::vector<dvub_rating> > dvub_it8;
typedef __gnu_cxx::__normal_iterator<dvub_e28 *, std::vector<dvub_e28> > dvub_it28;
typedef __gnu_cxx::__normal_iterator<dvub_subtitle *, std::vector<dvub_subtitle> > dvub_it16;

template dvub_it4 std::__uninitialized_copy_aux<dvub_it4, dvub_it4>(dvub_it4, dvub_it4, dvub_it4, __false_type);
template dvub_it8 std::__uninitialized_copy_aux<dvub_it8, dvub_it8>(dvub_it8, dvub_it8, dvub_it8, __false_type);
template dvub_it28 std::__uninitialized_copy_aux<dvub_it28, dvub_it28>(dvub_it28, dvub_it28, dvub_it28, __false_type);
template dvub_it16 std::__uninitialized_copy_aux<dvub_it16, dvub_it16>(dvub_it16, dvub_it16, dvub_it16, __false_type);

__asm__(".global FUN_081c7800\n.set FUN_081c7800, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP12dvub_contentSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c7880\n.set FUN_081c7880, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11dvub_ratingSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c78c0\n.set FUN_081c78c0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8dvub_e28St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c7920\n.set FUN_081c7920, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13dvub_subtitleSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
