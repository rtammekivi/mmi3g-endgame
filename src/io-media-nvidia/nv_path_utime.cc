/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 time=0x080459d8 utime=0x08045060 __get_errno_ptr=0x08045684 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <time.h>
#include <utime.h>
#include <errno.h>

struct gu_obj;
int gu_get_path(gu_obj *o, std::string &s) __asm__("FUN_080b8820");

struct gu_times {
    int x0;
    int x4;
    time_t mtime;
};

int gu_path_utime(gu_obj *o, gu_times *t) __asm__("FUN_0822b880");
int gu_path_utime(gu_obj *o, gu_times *t)
{
    std::string path;
    int bad = gu_get_path(o, path) < 0;
    if (__builtin_expect(bad, 0))
        return 0x8000000a;
    struct utimbuf ub;
    ub.actime = time(0);
    ub.modtime = t->mtime ? t->mtime : time(0);
    if (__builtin_expect(utime(path.c_str(), &ub) == 0, 1))
        return 0;
    errno = bad;
    return 0x8000000a;
}
