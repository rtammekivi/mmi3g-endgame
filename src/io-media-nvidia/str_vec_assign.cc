/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce=_ZNSt6vectorISsSaISsEEaSERKS1_=FUN_080c2ea0 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
typedef std::string S;
typedef VS::iterator str_it;
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPSsSt6vectorISsSaISsEEEES2_ET0_T_S8_S7_12__false_type, FUN_080c6820");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPSsSt6vectorISsSaISsEEEES6_ET0_T_S8_S7_12__false_type, FUN_080bda60");
__asm__(".set _ZSt24__uninitialized_copy_auxIPSsS0_ET0_T_S2_S1_12__false_type, FUN_080c6380");
__asm__(".set _ZSt26__uninitialized_fill_n_auxIN9__gnu_cxx17__normal_iteratorIPSsSt6vectorISsSaISsEEEEjSsET_S7_T0_RKT1_12__false_type, FUN_080c6a60");
__asm__(".set _ZSt4fillIN9__gnu_cxx17__normal_iteratorIPSsSt6vectorISsSaISsEEEESsEvT_S7_RKT0_, FUN_080c65a0");

namespace std {
extern template S *__uninitialized_copy_aux(str_it, str_it, S *, __false_type);
extern template str_it __uninitialized_copy_aux(str_it, str_it, str_it, __false_type);
extern template S *__uninitialized_copy_aux(S *, S *, S *, __false_type);
extern template str_it __uninitialized_fill_n_aux(str_it, unsigned, const S &, __false_type);
extern template S *__uninitialized_fill_n_aux(S *, unsigned, const S &, __false_type);
extern template void fill(str_it, str_it, const S &);
}
__asm__(".set _ZNSt6vectorISsSaISsEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKSsS1_EEEEPSsjT_S9_, FUN_080c6e20");

namespace std {
extern template S *__uninitialized_copy_aux(VS::const_iterator, VS::const_iterator, S *, __false_type);
extern template S *VS::_M_allocate_and_copy(unsigned, VS::const_iterator, VS::const_iterator);
}

template VS &VS::operator=(const VS &);
