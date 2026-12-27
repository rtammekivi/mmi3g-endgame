/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 _ZNSs6assignEPKcj=0x08044fe8 _ZNSs12_M_leak_hardEv=0x08045af8 stat=0x08045bf4 _ZNSs9_M_mutateEjjj=0x080458ac _ZNSs6resizeEj=0x080458ac _ZNSs6resizeEjc=0x080458ac _ZNSs15_M_replace_safeEjjPKcj=0x080458ac strlen=0x08045d20 memcmp=0x08045828 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>

struct FkStat {
    int x0[11];
    unsigned long st_mode;
    int x48[6];
};

#define FK_ISREG(m) (((m) & 0xf000) == 0x8000)
#define FK_ISDIR(m) (((m) & 0xf000) == 0x4000)

extern "C" int stat(const char *path, FkStat *st);

static inline bool nv_failed(int r) { return r < 0; }

struct FkPath {
    int GetPath(std::string *out) __asm__("FUN_080b8820");
    int GetKind(int *file, int *dir) __asm__("FUN_0822e000");
};

int FkPath::GetKind(int *const file, int *const dir)
{
    *dir = 0;
    *file = 0;
    std::string s;
    if (__builtin_expect(nv_failed(GetPath(&s)), 0))
        return 0x8000000a;
    if (s[s.size() - 1] == '/')
        s.resize(s.size() - 1);
    FkStat st;
    if (stat(s.c_str(), &st) == 0) {
        *file = FK_ISREG(st.st_mode);
        *dir = FK_ISDIR(st.st_mode);
        return 0;
    }
    return 0x8000000a;
}
