/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int me_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) me_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> me_ustr;
template<> void me_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> me_ustr::size_type me_ustr::_S_empty_rep_storage[4];
template<> me_ustr::size_type me_ustr::rfind(unsigned short c, me_ustr::size_type pos) const;
template<> me_ustr &me_ustr::replace(me_ustr::size_type pos, me_ustr::size_type n1, const unsigned short *s, me_ustr::size_type n2);

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNKSbItSt11char_traitsItESaItEE5rfindEtj, FUN_080bd380\n"
        ".set _ZNSbItSt11char_traitsItESaItEE7replaceEjjPKtj, FUN_080bb080");

struct CNvUnicode : me_ustr {
    CNvUnicode() {}
    CNvUnicode &operator=(const CNvUnicode &o);
    int ExtractLatin1(std::string &s) const;
};

int NvStricmp(const char *a, const char *b);

struct NvEnumRequest {
    char pad[32];
    std::vector<std::string> exts;
};

static inline bool me_ok(int r) { return r >= 0; }

struct CNvDirectory {
    static int MatchExtension(const NvEnumRequest &req, const CNvUnicode &name);
};

__asm__(".set _ZN10CNvUnicodeaSERKS_, FUN_080ba480\n"
        ".set _ZNK10CNvUnicode13ExtractLatin1ERSs, FUN_080b86c0\n"
        ".set _Z9NvStricmpPKcS0_, FUN_08180f40\n"
        ".global FUN_08173f60\n.set FUN_08173f60, _ZN12CNvDirectory14MatchExtensionERK13NvEnumRequestRK10CNvUnicode");

int CNvDirectory::MatchExtension(const NvEnumRequest &req, const CNvUnicode &name)
{
    CNvUnicode ext;
    if (req.exts.empty())
        return 0;
    ext = name;
    me_ustr::size_type pos = ext.rfind('.');
    if (pos != me_ustr::npos) {
        ext.erase(0, pos);
        std::string s;
        if (me_ok(ext.ExtractLatin1(s))) {
            for (std::vector<std::string>::const_iterator it = req.exts.begin(); it != req.exts.end(); ++it)
                if (NvStricmp(s.c_str(), it->c_str()) == 0)
                    return 0;
        }
    }
    return 0x8000000a;
}
