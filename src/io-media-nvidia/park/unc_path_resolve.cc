/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZSt20__throw_out_of_rangePKc=0x08045cf0 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 */
#include <pthread.h>
#pragma weak pthread_create
static inline int unr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) unr_gthr_##x()
#include <bits/c++config.h>
#include <bits/stringfwd.h>
#include <bits/char_traits.h>
#include <memory>
#include <bits/type_traits.h>
#include <iosfwd>
#include <bits/stl_iterator.h>
#include <bits/stl_function.h>
#include <bits/basic_string.h>

extern const char s_substr[] __asm__("s_082c1230");

template<> inline std::string std::string::substr(size_type pos, size_type n) const
{
    if (pos > this->size())
        __throw_out_of_range(s_substr);
    return basic_string(*this, pos, n);
}

#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

struct nv_uni {
    ustr s;
    nv_uni &operator=(const nv_uni &o) __asm__("FUN_080ba480");
    nv_uni Mid(unsigned pos, unsigned n) const __asm__("FUN_080ba5c0");
};

extern const char s_slash[] __asm__("s_082c122c");
int unr_get_path(const nv_uni *p, std::string &s) __asm__("FUN_080b8820");
int nv_socket_inet_addr(unsigned *out, const char *str) __asm__("FUN_0816e8c0");

int unc_path_resolve(const nv_uni *in, nv_uni *out, unsigned *addr) __asm__("FUN_08270ec0");
int unc_path_resolve(const nv_uni *in, nv_uni *const out, unsigned *addr)
{
    unsigned ip = 0;
    std::string s;
    unr_get_path(in, s);
    if (s.size() > 1 && s[0] == '/' && s[1] == '/') {
        std::string::size_type pos = s.find(s_slash, 2);
        if (pos != std::string::npos) {
            {
                std::string host = s.substr(2, pos - 2);
                nv_socket_inet_addr(&ip, host.c_str());
            }
            if (ip != (unsigned)-1 && ip != 0) {
                pos++;
                *out = in->Mid(pos, (unsigned)-1);
            } else
                ip = 0;
            __asm__ ("" : "+r" (ip));
        }
        if (addr)
            *addr = ip;
        return 0;
    }
    *out = *in;
    return 0x8000000a;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
