/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad -linkonce=_ZNSbItSt11char_traitsItESaItEEC1ERKS2_jj=FUN_080bb1c0 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
__asm__(".set _ZNSbItSt11char_traitsItESaItEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPtS2_EEEES6_T_S8_RKS1_St20forward_iterator_tag, FUN_080bb560");
extern const char s_check[] __asm__("s_082a6dec");

template<> inline ustr::iterator ustr::_M_check(size_type pos) const
{
    if (pos > this->size())
        std::__throw_out_of_range(s_check);
    return _M_ibegin() + pos;
}

template<> template<> unsigned short *ustr::_S_construct(ustr::iterator b, ustr::iterator e, const std::allocator<unsigned short> &a, std::forward_iterator_tag);

struct mk_tag {};
inline void *operator new(unsigned, void *p, mk_tag) throw() { return p; }
template <int N> void mk(void *p, const ustr &s, unsigned pos, unsigned n) { new (p, mk_tag()) ustr(s, pos, n); }
template void mk<0>(void *, const ustr &, unsigned, unsigned);
