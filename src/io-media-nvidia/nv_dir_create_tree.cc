/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ct_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ct_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ct_ustr;
template<> void ct_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ct_ustr::size_type ct_ustr::_S_empty_rep_storage[4];
template<> void ct_ustr::_M_leak_hard();
template<> void ct_ustr::resize(ct_ustr::size_type n, unsigned short c);
template<> ct_ustr::size_type ct_ustr::rfind(unsigned short c, ct_ustr::size_type pos) const throw();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE12_M_leak_hardEv, FUN_080afe00\n"
        ".set _ZNSbItSt11char_traitsItESaItEE6resizeEjt, FUN_080ba9a0\n"
        ".set _ZNKSbItSt11char_traitsItESaItEE5rfindEtj, FUN_080bd380");

struct CNvUnicode : ct_ustr {
    CNvUnicode() {}
    CNvUnicode(const CNvUnicode &o, int n = -1);
    CNvUnicode &operator=(const CNvUnicode &o);
    CNvUnicode substr(unsigned pos, unsigned n) const;
};

__asm__(".set _ZN10CNvUnicodeC1ERKS_i, FUN_080b7040\n"
        ".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZNK10CNvUnicode6substrEjj, FUN_080ba5c0");

static inline bool ct_ok(int r) { return r >= 0; }

struct CNvDirectory {
    static int Exists(const CNvUnicode &path, int &exists);
    static int CreatePath(const CNvUnicode &path);
    static int CreateTree(const CNvUnicode &path);
};

__asm__(".set _ZN12CNvDirectory6ExistsERK10CNvUnicodeRi, FUN_08175f80\n"
        ".set _ZN12CNvDirectory10CreatePathERK10CNvUnicode, FUN_0822bd60\n"
        ".global FUN_081747c0\n.set FUN_081747c0, _ZN12CNvDirectory10CreateTreeERK10CNvUnicode");

int CNvDirectory::CreateTree(const CNvUnicode &path)
{
    CNvUnicode p(path);
    CNvUnicode parent;
    if (__builtin_expect(p.empty(), 0))
        return 0x8000000f;
    if (p[p.length() - 1] == '/')
        p.resize(p.length() - 1);
    ct_ustr::size_type pos = p.rfind('/');
    if (pos != ct_ustr::npos) {
        parent = p.substr(0, pos);
        int exists;
        Exists(parent, exists);
        if (!exists)
            CreateTree(parent);
        if (ct_ok(CreatePath(p)))
            return 0;
    }
    return 0x8000000a;
}
