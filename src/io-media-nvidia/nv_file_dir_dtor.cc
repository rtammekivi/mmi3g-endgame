/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs20_S_empty_rep_storageE=0x083805e8 __cxa_call_unexpected=0x08045228 _ZTV6FrDrDt=0x082b95b8 _ZTV8FrDrBase=0x082b8984 _ZN6FrDrDt5CloseEv=0x0819bba0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>

struct FrDrFile;

struct FrDrBase {
    virtual void key();
    virtual ~FrDrBase() {}
};

struct FrDrDt : FrDrBase {
    virtual void key2();
    std::string path;
    std::string name;
    FrDrFile *file;
    long long pos;
    FrDrDt();
    virtual ~FrDrDt();
    virtual int Close();
};

FrDrDt::FrDrDt() : file(0)
{
}

FrDrDt::~FrDrDt()
{
    Close();
}

__asm__(".weak _ZNSs20_S_empty_rep_storageE");
__asm__(".set _ZTV6FrDrDt, d_082b95b8\n\t.set _ZTV8FrDrBase, d_082b8945 + 0x3f\n\t.set _ZN6FrDrDt5CloseEv, FUN_0819bba0");
extern "C" void FUN_0819a880(void)
    __attribute__((alias("_ZN6FrDrDtC2Ev")));
extern "C" void FUN_0819ab40(void)
    __attribute__((alias("_ZN6FrDrDtC1Ev")));
extern "C" void FUN_0819ae00(void)
    __attribute__((alias("_ZN6FrDrDtD2Ev")));
extern "C" void FUN_0819b1a0(void)
    __attribute__((alias("_ZN6FrDrDtD1Ev")));
extern "C" void FUN_0819b540(void)
    __attribute__((alias("_ZN6FrDrDtD0Ev")));
