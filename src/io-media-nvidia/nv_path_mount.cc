/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=FUN_080a74a0=d_0837aaf0 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 mount=0x08045a38 mkdir=0x08045dec __get_errno_ptr=0x08045684 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gm_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gm_gthr_##x()
#include <string>
#include <errno.h>
#include <sys/mount.h>
#include <sys/stat.h>

struct gu_uni {
    int x0;
};

struct gu_obj {
    gu_uni path;
    gu_uni dev;
    char pad8[12];
    int mounted;
};

extern const char s_cd[] __asm__("s_082a62a0");

int gu_get_path(gu_uni *u, std::string &s) __asm__("FUN_080b8820");
int gu_path_umount(gu_obj *o) __asm__("FUN_080a8620");

int gu_path_mount(gu_obj *o) __asm__("FUN_080a74a0");
int gu_path_mount(gu_obj *o)
{
    std::string dir;
    std::string dev;
    if (__builtin_expect(o->mounted != 0, 0))
        return 0x8000000a;
    gu_get_path(&o->path, dir);
    gu_get_path(&o->dev, dev);
    gu_path_umount(o);
    mkdir(dir.c_str(), 0777);
    errno = 0;
    if (mount(dev.c_str(), dir.c_str(), _MOUNT_READONLY | _MOUNT_NOEXEC | _MOUNT_NOSUID, s_cd, 0, 0) < 0 || errno != 0) {
        switch (errno) {
        case EPERM:
        case EACCES:
        case EBUSY:
            return 0x80000011;
        case ENODEV:
        case EINVAL:
            return 0x80000018;
        case ENOMEM:
            return 0x80000015;
        case EFAULT:
            return 0x8000000e;
        case ENOENT:
        case ENXIO:
        case ENOTBLK:
        case ENOTDIR:
        case ENAMETOOLONG:
            return 0x8000000f;
        default:
            return 0x8000000a;
        }
    }
    o->mounted = 1;
    return 0;
}
