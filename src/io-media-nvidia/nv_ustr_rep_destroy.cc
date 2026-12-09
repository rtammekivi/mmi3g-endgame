/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_ -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <string>

typedef std::basic_string<unsigned short> CNvUString;

__asm__(".global FUN_08063618\n.set FUN_08063618, _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_");
__asm__(".set _ZNSaIcEC1ItEERKSaIT_E, FUN_08063d04");

template void CNvUString::_Rep::_M_destroy(const std::allocator<unsigned short> &);
