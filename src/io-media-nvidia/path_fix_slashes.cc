/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
#include <string>

typedef std::basic_string<unsigned short> ustr;
extern const char s_check[] __asm__("s_082c124c");

template<> inline ustr::iterator ustr::_M_check(size_type pos) const
{
    if (pos > this->size())
        std::__throw_out_of_range(s_check);
    return _M_ibegin() + pos;
}
template<> void ustr::_M_leak_hard();
template<> ustr &ustr::replace(size_type pos, size_type n1, const unsigned short *s, size_type n2);

int path_fix_slashes(ustr &s, bool back) __asm__("FUN_08271b80");
int path_fix_slashes(ustr &s, bool back)
{
    bool unc;
    if (s.size() > 1 && ((s[0] == '\\' && s[1] == '\\') || (s[0] == '/' && s[1] == '/')))
        unc = true;
    else
        unc = false;
    if (back) {
        for (int i = unc ? 2 : 0; i < (int)s.size(); i++)
            if (s[i] == '/')
                s[i] = '\\';
    } else {
        for (int i = unc ? 2 : 0; i < (int)s.size(); i++)
            if (s[i] == '\\')
                s[i] = '/';
    }
    for (int i = s.size() - 1; i > 0; i--) {
        if (unc && i == 1)
            break;
        if (s[i] == '/' && s[i - 1] == '/')
            s.erase(i, 1);
        if (s[i] == '\\' && s[i - 1] == '\\')
            s.erase(i, 1);
    }
    return 0;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE12_M_leak_hardEv, FUN_080afe00\n"
        ".set _ZNSbItSt11char_traitsItESaItEE7replaceEjjPKtj, FUN_080bb080");
