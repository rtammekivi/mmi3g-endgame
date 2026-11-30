/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nd_gthr_##x()
#include <string>
#include <vector>

namespace std {
template<> inline bool char_traits<unsigned short>::eq(const unsigned short &a, const unsigned short &b) { return a == b; }
template<> inline bool char_traits<unsigned short>::lt(const unsigned short &a, const unsigned short &b) { return a < b; }
template<> inline int char_traits<unsigned short>::compare(const unsigned short *a, const unsigned short *b, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        if (!eq(a[i], b[i]))
            return lt(a[i], b[i]) ? -1 : 1;
    return 0;
}
}
typedef std::basic_string<unsigned short> nv_ustr;
template<> void nv_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

struct nv_uni {
    nv_ustr s;
};

struct NvStr3Item {
    nv_uni a, b, c;
    void *v0, *v1, *v2;
    int GetA(nv_uni *out) __asm__("FUN_080afbc0");
};

struct NvStr3List;
std::vector<NvStr3Item *>::iterator nv_str3_erase(NvStr3List *l, std::vector<NvStr3Item *>::iterator pos) throw()
    __asm__("FUN_080afda0");

struct NvStr3List {
    std::vector<NvStr3Item *> v;
    int Remove(const nv_uni &key);
};

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8\n"
        ".global FUN_080adb20\n.set FUN_080adb20, _ZN10NvStr3List6RemoveERK6nv_uni");

int NvStr3List::Remove(const nv_uni &key)
{
    nv_uni tmp;
    for (std::vector<NvStr3Item *>::iterator i = v.begin(); i != v.end(); ++i) {
        (*i)->GetA(&tmp);
        if (key.s == tmp.s) {
            delete *i;
            nv_str3_erase(this, i);
            return 0;
        }
    }
    return 0x8000000a;
}
