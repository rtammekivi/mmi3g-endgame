/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

gx_ustr *gx_from_utf8(gx_ustr *s, const char *c) __asm__("FUN_080b7640");

int fk_get_pair(void *o, int *a, int *b) __asm__("FUN_0822e000");

static inline int fk_pair_second(void *o, int &out)
{
    int a, b;
    int hr = fk_get_pair(o, &a, &b);
    bool ok = hr >= 0;
    if (ok)
        out = b;
    return hr;
}

int fk_pair_second_utf8(const char *n, int &out) __asm__("FUN_08176640");
int fk_pair_second_utf8(const char *n, int &out)
{
    gx_ustr s;
    return fk_pair_second(gx_from_utf8(&s, n), out);
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
