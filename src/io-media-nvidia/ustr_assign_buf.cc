/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZSt20__throw_length_errorPKc=0x08045468 memcpy=0x0804524c memmove=0x080450d8 */
#include <string>
#include <string.h>

namespace std {
template<> inline void char_traits<unsigned short>::assign(unsigned short &c1, const unsigned short &c2)
{
    c1 = c2;
}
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
extern template ustr &ustr::_M_replace_safe(ustr::iterator, ustr::iterator, const unsigned short *, const unsigned short *);
extern const char s_assign[] __asm__("s_082a6d60");

template<> ustr &ustr::assign(const unsigned short *__s, size_type __n)
{
    if (__n > this->max_size())
        std::__throw_length_error(s_assign);
    if (_M_rep()->_M_is_shared() || std::less<const unsigned short *>()(__s, _M_data())
        || std::less<const unsigned short *>()(_M_data() + this->size(), __s))
        return _M_replace_safe(_M_ibegin(), _M_iend(), __s, __s + __n);
    else {
        const size_type __pos = __s - _M_data();
        if (__pos >= __n)
            traits_type::copy(_M_data(), __s, __n);
        else if (__pos)
            traits_type::move(_M_data(), __s, __n);
        _M_rep()->_M_length = __n;
        _M_data()[__n] = _Rep::_S_terminal;
        return *this;
    }
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE15_M_replace_safeIPKtEERS2_N9__gnu_cxx17__normal_iteratorIPtS2_EESA_T_SB_, FUN_080baee0\n"
        ".global FUN_080baa60\n.set FUN_080baa60, _ZNSbItSt11char_traitsItESaItEE6assignEPKtj");
