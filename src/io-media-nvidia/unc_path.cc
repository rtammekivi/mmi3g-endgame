/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int unc_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) unc_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];
template<> void ustr::_M_leak_hard();
template<> ustr &ustr::append(const ustr &s);

struct nv_uni {
    ustr s;
    nv_uni &operator=(const char *c) __asm__("FUN_080b72e0");
    nv_uni &operator+=(const char *c) __asm__("FUN_080b7360");
    nv_uni &operator=(const nv_uni &o) __asm__("FUN_080ba480");
};

extern const char s_unc[] __asm__("s_082c1248");
extern const char s_slash[] __asm__("s_082c122c");

int nv_socket_inet_ntoa(char *out, unsigned addr) __asm__("FUN_0816e900");

int unc_path_prefix_host(nv_uni *path, unsigned *addr) __asm__("FUN_08271740");
int unc_path_prefix_host(nv_uni *path, unsigned *addr)
{
    if (*addr == 0)
        return 1;
    if (path->s.size() > 1 && path->s[0] == '/' && path->s[1] == '/')
        return 1;
    else {
        char buf[16];
        nv_socket_inet_ntoa(buf, *addr);
        nv_uni u;
        u = s_unc;
        u += buf;
        u += s_slash;
        u.s.append(path->s);
        *path = u;
    }
    return 0;
}

int unc_path_check(const nv_uni *path)
{
    if (path->s.size() > 1 && path->s[0] == '/' && path->s[1] == '/')
        return 0;
    return 0x8000000a;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE12_M_leak_hardEv, FUN_080afe00\n"
        ".set _ZNSbItSt11char_traitsItESaItEE6appendERKS2_, FUN_080b9a20");
