/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_out_of_rangePKc=0x08045cf0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

namespace std {
template<> inline void char_traits<unsigned short>::assign(unsigned short &a, const unsigned short &b) { a = b; }
}
typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> const unsigned short ustr::_Rep::_S_terminal;
template<> ustr::basic_string(const ustr &str, size_type pos, size_type n);
extern const char s_substr[] __asm__("s_082a6db8");

struct nv_uni {
    ustr s;
    nv_uni(const unsigned short *c, int n);
    nv_uni Mid(unsigned pos, unsigned n) const;
};

nv_uni nv_uni::Mid(unsigned pos, unsigned n) const
{
    if (pos > s.size())
        std::__throw_out_of_range(s_substr);
    return nv_uni(ustr(s, pos, n).c_str(), -1);
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep11_S_terminalE, 0x082a6f60\n"
        ".set _ZNSbItSt11char_traitsItESaItEEC1ERKS2_jj, FUN_080bb1c0\n"
        ".set _ZN6nv_uniC1EPKti, FUN_080b6640\n"
        ".global FUN_080ba5c0\n.set FUN_080ba5c0, _ZNK6nv_uni3MidEjj");
