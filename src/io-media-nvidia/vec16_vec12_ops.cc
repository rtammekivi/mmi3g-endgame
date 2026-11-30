/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=_ZNSt6vectorI6pv_e16SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_=d_0837f928,_ZNSt6vectorI6pv_e12SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_=d_0837f938 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int pv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) pv_gthr_##x()
#include <vector>
#include <string>

struct pv_e16 {
    unsigned w[4];
};

struct pv_e12 {
    unsigned w[3];
};

typedef std::vector<pv_e16> V16;
typedef std::vector<pv_e12> V12;

__asm__(".global FUN_08275480\n.set FUN_08275480, _ZNSt6vectorI6pv_e16SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_08275500\n.set FUN_08275500, _ZNSt6vectorI6pv_e16SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EE\n"
        ".global FUN_08275560\n.set FUN_08275560, _ZNSt6vectorI6pv_e16SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_08275840\n.set FUN_08275840, _ZNSt6vectorI6pv_e12SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_08275b20\n.set FUN_08275b20, _ZNSt6vectorI6pv_e12SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EE\n"
        ".global FUN_08275b80\n.set FUN_08275b80, _ZNSt6vectorI6pv_e12SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_\n"
        ".global FUN_08275c00\n.set FUN_08275c00, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP6pv_e16St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_08275c60\n.set FUN_08275c60, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP6pv_e12St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type");

template V16::iterator V16::erase(V16::iterator, V16::iterator);
template V16::iterator V16::erase(V16::iterator);
template void V16::_M_insert_aux(V16::iterator, const pv_e16 &);
template void V12::_M_insert_aux(V12::iterator, const pv_e12 &);
template V12::iterator V12::erase(V12::iterator);
template V12::iterator V12::erase(V12::iterator, V12::iterator);
