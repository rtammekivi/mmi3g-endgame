/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_out_of_rangePKc=0x08045cf0 memcpy=0x0804524c _ZSt19__throw_logic_errorPKc=0x080458c4 _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE=0x083807e8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

namespace std {
template<> inline unsigned short *char_traits<unsigned short>::copy(unsigned short *d, const unsigned short *s, size_t n)
{
    return (unsigned short *)memcpy(d, s, n * sizeof(unsigned short));
}
}
typedef std::basic_string<unsigned short> ustr;
extern const char s_null[] __asm__("s_082a6e04");

template<> ustr::size_type ustr::_S_empty_rep_storage[4];
template<> ustr::_Rep *ustr::_Rep::_S_create(size_type n, const std::allocator<unsigned short> &a);

template<> template<>
unsigned short *ustr::_S_construct(ustr::iterator b, ustr::iterator e, const std::allocator<unsigned short> &a,
                                   std::forward_iterator_tag)
{
    if (b == e && a == std::allocator<unsigned short>())
        return _S_empty_rep()._M_refcopy();
    if (__builtin_expect(b == ustr::iterator(), 0))
        std::__throw_logic_error(s_null);
    size_type dnew = static_cast<size_type>(std::distance(b, e));
    _Rep *r = _Rep::_S_create(dnew, a);
    try {
        _S_copy_chars(r->_M_refdata(), b, e);
    } catch (...) {
        r->_M_destroy(a);
        __throw_exception_again;
    }
    r->_M_length = dnew;
    r->_M_refdata()[dnew] = _Rep::_S_terminal;
    return r->_M_refdata();
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep9_S_createEjRKS1_, FUN_080b0120\n"
        ".global FUN_080bb560\n.set FUN_080bb560, _ZNSbItSt11char_traitsItESaItEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPtS2_EEEES6_T_S8_RKS1_St20forward_iterator_tag");
