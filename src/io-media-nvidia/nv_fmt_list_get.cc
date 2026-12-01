/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <vector>

struct T12 {
    std::string s;
    int a;
    int b;
};
typedef std::vector<T12> V12;
__asm__(".set _ZNSt6vectorI3T12SaIS0_EEaSERKS2_, FUN_080c2a20");
extern template V12 &V12::operator=(const V12 &);

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct nv_fmt_obj {
    char pad[0x388];
    V12 list;
    char mutex[8];
};

int nv_fmt_list_get(nv_fmt_obj *o, V12 *out) __asm__("FUN_080c2220");
int nv_fmt_list_get(nv_fmt_obj *o, V12 *out)
{
    fpm_lock l(o->mutex);
    *out = o->list;
    return 0;
}
