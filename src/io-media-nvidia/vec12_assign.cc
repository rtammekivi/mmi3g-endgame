/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad -linkonce=_ZNSt6vectorI3T12SaIS0_EEaSERKS2_=FUN_080c2a20 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
typedef std::string S;

struct T12 {
    S s;
    int a;
    int b;
};
typedef std::vector<T12> V12;
__asm__(".set _ZNSt6vectorI3T12SaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_080c6ce0");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK3T12St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_080c4f60");

namespace std {
extern template T12 *__uninitialized_copy_aux(V12::const_iterator, V12::const_iterator, T12 *, __false_type);
extern template T12 *V12::_M_allocate_and_copy(unsigned, V12::const_iterator, V12::const_iterator);
}

template V12 &V12::operator=(const V12 &);
