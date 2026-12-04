/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -fno-strict-aliasing */
/* asmtree-syms: _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7reserveEj=0x0804551c _ZNSs7replaceEjjPKcj=0x080454ec _ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc=0x080451b0 */
#include <string>

typedef std::basic_string<unsigned short> ustr;

long ustr_to_utf8(const ustr &u, std::string &s) __asm__("FUN_080b8820");

long ustr_to_utf8(const ustr &u, std::string &s)
{
    s.erase(s.begin(), s.end());
    unsigned n = 0;
    for (ustr::const_iterator it = u.begin(); it != u.end(); ++it) {
        if (*it > 0x7ff)
            n += 3;
        else if (*it > 0x7f)
            n += 2;
        else
            n += 1;
    }
    s.reserve(n);
    for (ustr::const_iterator it = u.begin(); it != u.end(); ++it) {
        if (*it > 0x7ff) {
            s.push_back((char)(*it >> 12 | 0xe0));
            s.push_back((char)((*it >> 6 & 0x3f) | 0x80));
            s.push_back((char)((*it & 0x3f) | 0x80));
        } else if (*it > 0x7f) {
            s.push_back((char)((*it >> 6 & 0x1f) | 0xc0));
            s.push_back((char)((*it & 0x3f) | 0x80));
        } else
            s.push_back((char)*it);
    }
    return 0;
}
