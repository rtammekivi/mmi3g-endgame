/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fp_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fp_gthr_##x()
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
typedef std::basic_string<unsigned short> fp_ustr;
template<> void fp_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> void fp_ustr::_M_leak_hard();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE12_M_leak_hardEv, FUN_080afe00");

struct CNvUnicode : fp_ustr {
    CNvUnicode() {}
    CNvUnicode &operator=(const CNvUnicode &o);
    CNvUnicode &assign(const CNvUnicode &o, unsigned pos, unsigned n);
    CNvUnicode substr(unsigned pos, unsigned n) const;
};

__asm__(".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZN10CNvUnicode6assignERKS_jj, FUN_080b9a60\n"
        ".set _ZNK10CNvUnicode6substrEjj, FUN_080ba5c0");

struct NvStr3Item {
    int GetA(CNvUnicode *out) __asm__("FUN_080afbc0");
};

struct NvStr3List {
    std::vector<NvStr3Item *> v;
    int FindPath(const CNvUnicode &path, NvStr3Item **out);
};

__asm__(".global FUN_080ae3e0\n.set FUN_080ae3e0, _ZN10NvStr3List8FindPathERK10CNvUnicodePP10NvStr3Item");

int NvStr3List::FindPath(const CNvUnicode &path, NvStr3Item **out)
{
    CNvUnicode name;
    CNvUnicode trimmed;
    bool slash = path[path.length() - 1] == '/' || path[path.length() - 1] == '\\';
    if (slash)
        trimmed.assign(path, 0, path.length() - 1);
    else
        trimmed = path;
    for (std::vector<NvStr3Item *>::iterator i = v.begin(); i != v.end(); ++i) {
        (*i)->GetA(&name);
        if (path == name || trimmed == name) {
            *out = *i;
            return 0;
        }
        if ((name[name.length() - 1] == '/' || name[name.length() - 1] == '\\')
            && name.substr(0, name.length() - 1) == trimmed) {
            *out = *i;
            return 0;
        }
    }
    return 0x8000000a;
}
