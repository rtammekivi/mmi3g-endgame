/* asmtree-cflags: -gcc=q3.3 -nopad -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: sscanf=0x08045864 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string.h>
#include <string>
#include <stdio.h>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];

int ustr_to_latin1(const ustr *u, std::string *s) __asm__("FUN_080b86c0");
extern const char s_fmt_u[] __asm__("s_082a6d78");
extern const char s_fmt_d[] __asm__("s_082a6d7c");
extern const char s_fmt_f[] __asm__("s_082a6d80");
extern const char s_fmt_lf[] __asm__("s_082a6d84");

static inline bool nv_ok(int r) { return r >= 0; }

struct nv_uni {
    ustr s;
    long to_uint(unsigned &v) const;
    long to_int(int &v) const;
    long to_float(float &v) const;
    long to_double(double &v) const;
};

long nv_uni::to_uint(unsigned &v) const
{
    std::string t;
    if (__builtin_expect(nv_ok(ustr_to_latin1(&s, &t)), 1)) {
        if (sscanf(t.c_str(), s_fmt_u, &v) == 1)
            return 0;
        v = 0;
    }
    return 0x8000000a;
}

long nv_uni::to_int(int &v) const
{
    std::string t;
    if (__builtin_expect(nv_ok(ustr_to_latin1(&s, &t)), 1)) {
        if (sscanf(t.c_str(), s_fmt_d, &v) == 1)
            return 0;
        v = 0;
    }
    return 0x8000000a;
}

long nv_uni::to_float(float &v) const
{
    std::string t;
    if (__builtin_expect(nv_ok(ustr_to_latin1(&s, &t)), 1)) {
        if (sscanf(t.c_str(), s_fmt_f, &v) != 1)
            v = 0;
        return 0;
    }
    return 0x8000000a;
}

long nv_uni::to_double(double &v) const
{
    std::string t;
    if (__builtin_expect(nv_ok(ustr_to_latin1(&s, &t)), 1)) {
        if (sscanf(t.c_str(), s_fmt_lf, &v) != 1)
            v = 0;
        return 0;
    }
    return 0x8000000a;
}

__asm__(".global FUN_080b8a60\n.set FUN_080b8a60, _ZNK6nv_uni7to_uintERj\n"
        ".global FUN_080b8e40\n.set FUN_080b8e40, _ZNK6nv_uni6to_intERi\n"
        ".global FUN_080b9220\n.set FUN_080b9220, _ZNK6nv_uni8to_floatERf\n"
        ".global FUN_080b9600\n.set FUN_080b9600, _ZNK6nv_uni9to_doubleERd");
