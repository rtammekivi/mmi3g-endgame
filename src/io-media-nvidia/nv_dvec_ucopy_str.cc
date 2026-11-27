/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int dvst_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) dvst_gthr_##x()
#include <vector>
#include <string>

struct dvst_str {
    std::string s;
    dvst_str(const dvst_str &o, int n = -1);
};

struct dvst_pair {
    dvst_str a;
    dvst_str b;
};

struct dvst_item {
    unsigned a;
    dvst_str name;
};

struct dvst_item2 {
    unsigned char lang[4];
    dvst_str name;
    dvst_str text;
};

typedef __gnu_cxx::__normal_iterator<dvst_pair *, std::vector<dvst_pair> > dvst_itp;
typedef __gnu_cxx::__normal_iterator<dvst_item *, std::vector<dvst_item> > dvst_it;
typedef __gnu_cxx::__normal_iterator<dvst_item2 *, std::vector<dvst_item2> > dvst_it2;

template dvst_itp std::__uninitialized_copy_aux<dvst_itp, dvst_itp>(dvst_itp, dvst_itp, dvst_itp, __false_type);
template dvst_it std::__uninitialized_copy_aux<dvst_it, dvst_it>(dvst_it, dvst_it, dvst_it, __false_type);
template dvst_it2 std::__uninitialized_copy_aux<dvst_it2, dvst_it2>(dvst_it2, dvst_it2, dvst_it2, __false_type);

__asm__(".set _ZN8dvst_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"
        ".global FUN_081cb660\n.set FUN_081cb660, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvst_pairSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081cbb00\n.set FUN_081cbb00, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9dvst_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081cbd40\n.set FUN_081cbd40, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10dvst_item2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");
