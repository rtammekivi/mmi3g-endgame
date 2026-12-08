/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZNSbItSt11char_traitsItESaItEED1Ev -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <string>

typedef std::basic_string<unsigned short> CNvUString;
template<> void CNvUString::_Rep::_M_dispose(const std::allocator<unsigned short> &);

__asm__(".global FUN_08062e24\n.set FUN_08062e24, _ZNSbItSt11char_traitsItESaItEED1Ev");
__asm__(".set _ZNKSbItSt11char_traitsItESaItEE6_M_repEv, FUN_08062f74");
__asm__(".set _ZNKSbItSt11char_traitsItESaItEE13get_allocatorEv, FUN_08062f3c");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_disposeERKS1_, FUN_08062fa0");
__asm__(".set _ZNSaItED1Ev, FUN_08063a36");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE12_Alloc_hiderD1Ev, FUN_080638d0");

void nv_ustr_use(CNvUString *s) __attribute__((section(".gnu.linkonce.t.nv_ustr_use")));
void nv_ustr_use(CNvUString *s)
{
    s->~CNvUString();
}
