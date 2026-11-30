/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSs12_M_leak_hardEv=0x08045af8 _ZNSs7reserveEj=0x0804551c _ZNSs7replaceEjjPKcj=0x080454ec _ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_jc=0x080451b0 */
#include <string>

typedef std::basic_string<unsigned short> ustr;

long ustr_to_latin1(const ustr &u, std::string &s) __asm__("FUN_080b86c0");

long ustr_to_latin1(const ustr &u, std::string &s)
{
    long r = 0;
    s.erase(s.begin(), s.end());
    s.reserve(u.size());
    for (ustr::const_iterator it = u.begin(); it != u.end(); ++it) {
        if (*it <= 0xff)
            s.push_back((char)*it);
        else {
            s.push_back('~');
            r = 0x8000000a;
        }
    }
    return r;
}
