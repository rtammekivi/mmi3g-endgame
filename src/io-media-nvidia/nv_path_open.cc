/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -lsda=_ZN7gu_path9open_fileEPP10gu_fd_file=d_0837ab44 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 stat=0x08045bf4 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <fcntl.h>

struct gu_obj {
    int x0;
};
int gu_get_path(gu_obj *o, std::string &s) __asm__("FUN_080b8820");

struct gu_fd_file {
    gu_fd_file(int fd);
    char pad[188];
};
__asm__(".set _ZN10gu_fd_fileC1Ei, FUN_080a9a00");

struct gu_path {
    void *vt;
    gu_obj path;
    long open_file(gu_fd_file **out);
};
__asm__(".global FUN_080a8b00\n.set FUN_080a8b00, _ZN7gu_path9open_fileEPP10gu_fd_file");

long gu_path::open_file(gu_fd_file **out)
{
    std::string p;
    gu_get_path(&path, p);
    int fd = open(p.c_str(), O_NONBLOCK);
    if (fd < 0)
        return 0x8000000a;
    *out = new gu_fd_file(fd);
    return 0;
}
