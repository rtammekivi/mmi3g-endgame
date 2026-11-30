/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_length_errorPKc=0x08045468 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> template<> ustr::basic_string(const unsigned short *b, const unsigned short *e, const std::allocator<unsigned short> &a);
template<> template<> ustr &ustr::_M_replace_safe(ustr::iterator i1, ustr::iterator i2, ustr::iterator k1, ustr::iterator k2);

template<> template<>
ustr &ustr::_M_replace(ustr::iterator i1, ustr::iterator i2, const unsigned short *k1, const unsigned short *k2,
                       std::input_iterator_tag)
{
    const basic_string s(k1, k2);
    return _M_replace_safe(i1, i2, s._M_ibegin(), s._M_iend());
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE15_M_replace_safeIN9__gnu_cxx17__normal_iteratorIPtS2_EEEERS2_S7_S7_T_S9_, FUN_080bb8a0\n"
        ".set _ZNSbItSt11char_traitsItESaItEEC1IPKtEET_S6_RKS1_, FUN_080bb940\n"
        ".global FUN_080bb2e0\n.set FUN_080bb2e0, _ZNSbItSt11char_traitsItESaItEE10_M_replaceIPKtEERS2_N9__gnu_cxx17__normal_iteratorIPtS2_EESA_T_SB_St18input_iterator_tag");
