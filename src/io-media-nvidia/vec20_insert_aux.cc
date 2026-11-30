/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce=_ZNSt6vectorI3T20SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_=FUN_080c32a0 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
typedef std::string S;

struct T20 {
    S s;
    VS v;
    int a;
};
typedef std::vector<T20> V20;

namespace std { extern template S *__uninitialized_copy_aux(VS::const_iterator, VS::const_iterator, S *, __false_type); }
namespace std { extern template V20::iterator __uninitialized_copy_aux(V20::iterator, V20::iterator, V20::iterator, __false_type); }
__asm__(".set _ZNSt6vectorISsSaISsEEaSERKS1_, FUN_080c2ea0");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP3T20St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_080c5b00");

namespace std {
extern template VS &VS::operator=(const VS &);
}

template void V20::_M_insert_aux(V20::iterator, const T20 &);
