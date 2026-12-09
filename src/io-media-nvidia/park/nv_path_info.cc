/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 stat=0x08045bf4 gmtime=0x08045cfc strftime=0x08045bdc _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <sys/stat.h>
#include <time.h>

struct gu_str {
    char *p;
    gu_str &operator=(const gu_str &o);
};
__asm__(".set _ZN6gu_straSERKS_, FUN_080ba480");
int gu_get_path(const gu_str *name, std::string &s) __asm__("FUN_080b8820");
void gu_str_assign(gu_str *dst, const char *s) __asm__("FUN_080b72e0");
extern const char gu_date_fmt[] __asm__("s_082bc998");

struct gu_info {
    gu_str name;
    gu_str date;
    unsigned long long mtime;
    unsigned long long size;
};

int gu_path_info(const gu_str *name, gu_info *info) __asm__("FUN_0822af00");
int gu_path_info(const gu_str *name, gu_info *info)
{
    std::string path;
    if (__builtin_expect(gu_get_path(name, path) < 0, 0))
        return 0x8000000a;
    info->name = *name;
    struct stat st;
    int r = stat(path.c_str(), &st);
    if (__builtin_expect(r == 0, 1)) {
        info->size = (unsigned long)st.st_size;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        info->mtime = st.st_mtime;
        char buf[16];
        strftime(buf, 16, gu_date_fmt, gmtime(&st.st_mtime));
        { register __typeof__(info) info_h __asm__("r10") = info;
        gu_str_assign(&info_h->date, buf);
        }
        return 0;
    }
    return 0x8000000a;
}
