/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ho_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ho_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ho_ustr;
template<> void ho_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ho_ustr::size_type ho_ustr::_S_empty_rep_storage[4];

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZN10CNvUnicode10AssignUTF8EPKc, FUN_080b7640");

struct CNvUnicode : ho_ustr {
    int AssignUTF8(const char *s);
};

struct DvdDrive {
    char pad[0x818];
    int auth;
};

static inline bool NV_FAILED(int r) { return r < 0; }

int dvd_open(DvdDrive *d, int dev) __asm__("FUN_080c8300");

int dvd_open_path(DvdDrive *d, const char *path, int dev) __asm__("FUN_080c7640");
int dvd_open_path(DvdDrive *d, const char *path, int dev)
{
    CNvUnicode u;
    u.AssignUTF8(path);
    d->auth = 0;
    if (__builtin_expect(dev != 0, 1)) {
        int r = dvd_open(d, dev);
        if (NV_FAILED(r))
            return r;
    } else
        return 0x8000000a;
    return 0;
}
