/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 mkdir=0x08045dec rmdir=0x080453a8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <sys/stat.h>
#include <unistd.h>

struct gu_obj;
int gu_get_path(gu_obj *o, std::string &s) __asm__("FUN_080b8820");

int gu_path_mkdir(gu_obj *o) __asm__("FUN_0822bd60");
int gu_path_mkdir(gu_obj *o)
{
    std::string path;
    if (gu_get_path(o, path) < 0)
        return 0x8000000a;
    if (mkdir(path.c_str(), 0755) == -1)
        return 0x8000000a;
    return 0;
}

int gu_path_rmdir(gu_obj *o) __asm__("FUN_0822c200");
int gu_path_rmdir(gu_obj *o)
{
    std::string path;
    if (gu_get_path(o, path) < 0)
        return 0x8000000a;
    if (rmdir(path.c_str()) == -1)
        return 0x8000000a;
    return 0;
}
