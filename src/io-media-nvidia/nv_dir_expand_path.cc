/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 realpath=0x080453fc _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ge_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ge_gthr_##x()
#include <string>
#include <stdlib.h>

typedef std::basic_string<unsigned short> ge_ustr;
template<> void ge_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ge_ustr::size_type ge_ustr::_S_empty_rep_storage[4];
template<> void ge_ustr::_M_leak_hard();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE12_M_leak_hardEv, FUN_080afe00");

struct CNvUnicode : ge_ustr {
    CNvUnicode() {}
    CNvUnicode &operator=(const CNvUnicode &o);
    CNvUnicode &operator+=(const CNvUnicode &o);
    int ExtractUTF8(std::string &s) const;
    int AssignUTF8(const char *s);
};

static inline bool ge_ok(int r) { return r >= 0; }

struct CNvDirectory {
    static int ExpandPath(const CNvUnicode &base, CNvUnicode &path);
};

__asm__(".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZN10CNvUnicodepLERKS_, FUN_080ba4c0\n"
        ".set _ZNK10CNvUnicode11ExtractUTF8ERSs, FUN_080b8820\n"
        ".set _ZN10CNvUnicode10AssignUTF8EPKc, FUN_080b7640\n"
        ".global FUN_0822c6c0\n.set FUN_0822c6c0, _ZN12CNvDirectory10ExpandPathERK10CNvUnicodeRS0_");

int CNvDirectory::ExpandPath(const CNvUnicode &base, CNvUnicode &path)
{
    CNvUnicode full;
    std::string utf8;
    char buf[1024];
    if (path[0] != '/') {
        full = base;
        full += path;
        if (ge_ok(full.ExtractUTF8(utf8))) {
            if (__builtin_expect(realpath(utf8.c_str(), buf) != 0, 1))
                path.AssignUTF8(buf);
            else
                return 0x8000000a;
        }
    }
    return 0;
}
