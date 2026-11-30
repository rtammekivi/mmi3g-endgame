/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: d_082c4fa4=0x082c4fa4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string.h>
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];
template<> ustr &ustr::replace(size_type pos, size_type n1, const unsigned short *s, size_type n2);
ustr::size_type ustr_rfind(const ustr *s, unsigned short c, ustr::size_type pos) throw() __asm__("FUN_080bd380");

struct nv_uni {
    ustr s;
    nv_uni(const nv_uni &o, int n = -1);
};

int ustr_to_latin1(const nv_uni *u, std::string *s) __asm__("FUN_080b86c0");
int fm_stricmp(const char *a, const char *b) __asm__("FUN_08180f40");

struct nv_format {
    const char *ext;
    int fmt;
    int caps;
};

extern const nv_format nv_formats[60] __asm__("d_082c4fa4");

int nv_uni_media_type(const nv_uni &f, int *type) __asm__("FUN_080bbee0");
extern "C" int nv_set_format(int fmt, int caps, int *pcm) __asm__("FUN_080bc600");

int nv_uni_media_type(const nv_uni &f, int *type)
{
    unsigned i;

    *type = 0;
    nv_uni tmp(f);
    std::string s;
    tmp.s.erase(0, ustr_rfind(&tmp.s, '.', ustr::npos));
    if (ustr_to_latin1(&tmp, &s) < 0)
        return 0x8000000a;
    for (i = 0; i < 60; i++) {
        if (fm_stricmp(s.c_str(), nv_formats[i].ext) == 0) {
            *type = nv_formats[i].fmt;
            break;
        }
    }
    return 0;
}

int nv_set_format(int fmt, int caps, int *pcm)
{
    if (pcm) {
        *pcm = 0;
        if (fmt == 5 || fmt == 6 || fmt == 10)
            *pcm = 1;
    }
    for (unsigned i = 0; i < 60; i++) {
        if (nv_formats[i].fmt == fmt && (nv_formats[i].caps & caps))
            return 0;
    }
    return 0x8000000a;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE7replaceEjjPKtj, FUN_080bb080\n"
        ".set _ZN6nv_uniC1ERKS_i, FUN_080b7040");

int nv_uni_clear(nv_uni *u) __asm__("FUN_080ba520");
int nv_uni_assign_latin1(nv_uni *u, const char *s) __asm__("FUN_080b72e0");

int nv_format_ext(int fmt, nv_uni *ext) __asm__("FUN_080bc660");
int nv_format_ext(int fmt, nv_uni *ext)
{
    nv_uni_clear(ext);
    for (unsigned i = 0; i < 60; i++) {
        if (nv_formats[i].fmt == fmt) {
            nv_uni_assign_latin1(ext, nv_formats[i].ext);
            return 0;
        }
    }
    return 0x8000000a;
}
