/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string.h>
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];
template<> void ustr::resize(size_type n, unsigned short c);
const unsigned short *ustr_c_str(const ustr *s) throw() __asm__("FUN_080ba500");
unsigned ustr_find(ustr *s, unsigned short c, unsigned pos) throw() __asm__("FUN_080bae80");
template<> void ustr::clear();

template<> ustr &ustr::assign(const unsigned short *c, size_type n);

static inline int ulen(const unsigned short *s)
{
    const unsigned short *p = s;
    while (*p)
        ++p;
    return p - s;
}

struct nv_uni {
    ustr s;
    nv_uni(const ustr &o, int n);
};

nv_uni::nv_uni(const ustr &o, int n)
{
    if (n != -1) {
        s.assign(ustr_c_str(&o), n);
    } else {
        ustr *t = &s;
        const unsigned short *b = ustr_c_str(&o);
        t->assign(b, ulen(b));
    }
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE6assignEPKtj, FUN_080baa60\n"
        ".global FUN_080b6da0\n.set FUN_080b6da0, _ZN6nv_uniC2ERKSbItSt11char_traitsItESaItEEi\n"
        ".global FUN_080b7040\n.set FUN_080b7040, _ZN6nv_uniC1ERKSbItSt11char_traitsItESaItEEi");
