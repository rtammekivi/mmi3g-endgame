/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZNSt6vectorI7isv_entSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_=FUN_08293aa0 -lsda=FUN_08293aa0=d_0837feb0 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int svu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) svu_gthr_##x()
#include <vector>
#include <string>

struct svu_str {
    std::string s;
    svu_str(const svu_str &o, int n = -1);
    svu_str &operator=(const svu_str &o);
};

struct isv_ent {
    int id;
    svu_str a;
    svu_str b;
};

typedef std::vector<isv_ent>::iterator NI;

__asm__(".set _ZN7svu_straSERKS_, FUN_080ba480\n"
        ".set _ZN7svu_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618");

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP7isv_entSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_08294b00");

template void std::vector<isv_ent>::_M_insert_aux(std::vector<isv_ent>::iterator, const isv_ent &);
