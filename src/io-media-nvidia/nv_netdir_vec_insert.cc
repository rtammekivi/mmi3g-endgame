/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZNSt6vectorI8ndv_itemSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_=FUN_08280000,_ZNSt6vectorI8ndv_itemSaIS0_EE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPS0_S2_EEjRKS0_=FUN_08280200,_ZNSt6vectorI7ndv_strSaIS0_EE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPS0_S2_EEjRKS0_=FUN_08280940,_ZNSt6vectorI9ndv_item2SaIS0_EE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPS0_S2_EEjRKS0_=FUN_08281060 -lsda=FUN_08280000=d_0837fb4b,FUN_08280200=d_0837fb7c,FUN_08280940=d_0837fb98,FUN_08281060=d_0837fbb4 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ndvi_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ndvi_gthr_##x()
#include <vector>
#include <string>

struct ndv_str {
    std::string s;
    ndv_str(const ndv_str &o, int n = -1);
    ndv_str &operator=(const ndv_str &o);
};
__asm__(".set _ZN7ndv_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZN7ndv_straSERKS_, FUN_080ba480\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8ndv_itemSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08230900\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9ndv_item2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08230b40\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP7ndv_strSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08273260\n"
        ".set _ZSt24__uninitialized_copy_auxIP8ndv_itemS1_ET0_T_S3_S2_12__false_type, FUN_082817a0\n"
        ".set _ZSt4fillIN9__gnu_cxx17__normal_iteratorIP8ndv_itemSt6vectorIS2_SaIS2_EEEES2_EvT_S8_RKT0_, FUN_082819e0\n"
        ".set _ZSt26__uninitialized_fill_n_auxIP8ndv_itemjS0_ET_S2_T0_RKT1_12__false_type, FUN_08281a40\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP8ndv_itemSt6vectorIS2_SaIS2_EEEES3_ET0_T_S9_S8_12__false_type, FUN_08281c60\n"
        ".set _ZSt26__uninitialized_fill_n_auxIN9__gnu_cxx17__normal_iteratorIP8ndv_itemSt6vectorIS2_SaIS2_EEEEjS2_ET_S8_T0_RKT1_12__false_type, FUN_08281ea0\n"
        ".set _ZSt24__uninitialized_copy_auxIP7ndv_strS1_ET0_T_S3_S2_12__false_type, FUN_082820e0\n"
        ".set _ZSt4fillIN9__gnu_cxx17__normal_iteratorIP7ndv_strSt6vectorIS2_SaIS2_EEEES2_EvT_S8_RKT0_, FUN_08282300\n"
        ".set _ZSt26__uninitialized_fill_n_auxIP7ndv_strjS0_ET_S2_T0_RKT1_12__false_type, FUN_08282360\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP7ndv_strSt6vectorIS2_SaIS2_EEEES3_ET0_T_S9_S8_12__false_type, FUN_08282580\n"
        ".set _ZSt26__uninitialized_fill_n_auxIN9__gnu_cxx17__normal_iteratorIP7ndv_strSt6vectorIS2_SaIS2_EEEEjS2_ET_S8_T0_RKT1_12__false_type, FUN_082827c0\n"
        ".set _ZSt24__uninitialized_copy_auxIP9ndv_item2S1_ET0_T_S3_S2_12__false_type, FUN_08282a00\n"
        ".set _ZSt4fillIN9__gnu_cxx17__normal_iteratorIP9ndv_item2St6vectorIS2_SaIS2_EEEES2_EvT_S8_RKT0_, FUN_08282c20\n"
        ".set _ZSt26__uninitialized_fill_n_auxIP9ndv_item2jS0_ET_S2_T0_RKT1_12__false_type, FUN_08282c80\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9ndv_item2St6vectorIS2_SaIS2_EEEES3_ET0_T_S9_S8_12__false_type, FUN_08282ea0\n"
        ".set _ZSt26__uninitialized_fill_n_auxIN9__gnu_cxx17__normal_iteratorIP9ndv_item2St6vectorIS2_SaIS2_EEEEjS2_ET_S8_T0_RKT1_12__false_type, FUN_082830e0");

struct ndv_item {
    ndv_str name;
    unsigned v;
};

struct ndv_item2 {
    unsigned v;
    ndv_str name;
};
typedef ndv_str S;
typedef ndv_item A;
typedef ndv_item2 E;
typedef std::vector<S>::iterator SI;
typedef std::vector<S>::const_iterator SC;
typedef std::vector<E>::iterator EI;
typedef std::vector<E>::const_iterator EC;
typedef std::vector<A>::iterator AI;
typedef std::vector<A>::const_iterator AC;

namespace std {
template<> A *__uninitialized_copy_aux<A *, A *>(A *, A *, A *, __false_type);
template<> void fill<AI, A>(AI, AI, const A &);
template<> A *__uninitialized_fill_n_aux<A *, unsigned, A>(A *, unsigned, const A &, __false_type);
template<> A *__uninitialized_copy_aux<AI, A *>(AI, AI, A *, __false_type);
template<> AI __uninitialized_copy_aux<AI, AI>(AI, AI, AI, __false_type);
template<> AI __uninitialized_fill_n_aux<AI, unsigned, A>(AI, unsigned, const A &, __false_type);
template<> S *__uninitialized_copy_aux<S *, S *>(S *, S *, S *, __false_type);
template<> void fill<SI, S>(SI, SI, const S &);
template<> S *__uninitialized_fill_n_aux<S *, unsigned, S>(S *, unsigned, const S &, __false_type);
template<> S *__uninitialized_copy_aux<SI, S *>(SI, SI, S *, __false_type);
template<> SI __uninitialized_copy_aux<SI, SI>(SI, SI, SI, __false_type);
template<> SI __uninitialized_fill_n_aux<SI, unsigned, S>(SI, unsigned, const S &, __false_type);
template<> E *__uninitialized_copy_aux<E *, E *>(E *, E *, E *, __false_type);
template<> void fill<EI, E>(EI, EI, const E &);
template<> E *__uninitialized_fill_n_aux<E *, unsigned, E>(E *, unsigned, const E &, __false_type);
template<> E *__uninitialized_copy_aux<EI, E *>(EI, EI, E *, __false_type);
template<> EI __uninitialized_copy_aux<EI, EI>(EI, EI, EI, __false_type);
template<> EI __uninitialized_fill_n_aux<EI, unsigned, E>(EI, unsigned, const E &, __false_type);

template AI vector<A>::erase(AI, AI);
template void vector<A>::_M_fill_insert(AI, size_type, const A &);
template void vector<S>::_M_fill_insert(SI, size_type, const S &);
template void vector<E>::_M_fill_insert(EI, size_type, const E &);
}
