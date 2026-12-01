/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZNSbItSt11char_traitsItESaItEE9_M_mutateEjjj=FUN_080afe40 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_out_of_rangePKc=0x08045cf0 memcpy=0x0804524c _ZSt19__throw_logic_errorPKc=0x080458c4 _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE=0x083807e8 _ZSt20__throw_length_errorPKc=0x08045468 _ZNSaIcE8allocateEjPKv=0x080451e0 memmove=0x080450d8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

namespace std {
template<> inline unsigned short *char_traits<unsigned short>::copy(unsigned short *d, const unsigned short *s, size_t n)
{
    return (unsigned short *)memcpy(d, s, n * sizeof(unsigned short));
}
template<> inline unsigned short *char_traits<unsigned short>::move(unsigned short *d, const unsigned short *s, size_t n)
{
    return (unsigned short *)memmove(d, s, n * sizeof(unsigned short));
}
}
typedef std::basic_string<unsigned short> ustr;
template<> ustr::_Rep *ustr::_Rep::_S_create(size_type n, const std::allocator<unsigned short> &a);
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &a) throw();

template void ustr::_M_mutate(size_type, size_type, size_type);
