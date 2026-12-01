/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=_ZN7gu_path5ejectEv=d_0837aaa4 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 open=0x08045d38 devctl=0x08045690 close=0x08045e10 _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");

extern const char s_devctl_failed[] __asm__("s_082a625c");

static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = new char[0x2000];
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

struct gu_obj {
    int x0;
};
int gu_get_path(gu_obj *o, std::string &s) __asm__("FUN_080b8820");

struct gu_path {
    void *vt;
    gu_obj path;
    long eject();
};
__asm__(".global FUN_080a6280\n.set FUN_080a6280, _ZN7gu_path5ejectEv");

long gu_path::eject()
{
    std::string p;
    gu_get_path(&path, p);
    int fd = open(p.c_str(), O_NONBLOCK);
    if (fd >= 0) {
        int r = devctl(fd, 0xc01, 0, 0, 0);
        close(fd);
        if (r != 0) {
            nv_trace_nop(nv_trace_get(), 1, s_devctl_failed, r);
            return 0x8000000b;
        }
        return 0;
    }
    return 0x8000000a;
}
