/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;

struct T12 {
    std::string s;
    int a;
    int b;
};
struct T20 {
    std::string s;
    VS v;
    int a;
};

struct CNvMutex {
    int d[2];
    CNvMutex();
    ~CNvMutex();
};
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");

struct nv_ent {
    T20 d;
    long used;
    int x24;
    nv_ent() : used(0), x24(0) {}
};

struct INvDiagnostics {
    virtual int Alloc(const char *name, int *out) = 0;
    virtual int Free(int i) = 0;
    virtual int Resize(int i, int n) = 0;
    virtual int Set(int i, int k, const char *str) = 0;
    virtual int SetVal(int i, int v) = 0;
    virtual int List(std::vector<T20> *out) = 0;
    virtual int Add(const char *name, int id, int b) = 0;
    virtual int Remove(int id) = 0;
    virtual int ListGet(std::vector<T12> *out) = 0;
    virtual ~INvDiagnostics() {}
};

struct CNvDiagnostics : INvDiagnostics {
    int count;
    nv_ent ent[32];
    std::vector<T12> list;
    CNvMutex list_lock;
    CNvMutex lock;
    CNvDiagnostics();
    int Alloc(const char *name, int *out);
    int Free(int i);
    int Resize(int i, int n);
    int Set(int i, int k, const char *str);
    int SetVal(int i, int v);
    int List(std::vector<T20> *out);
    int Add(const char *name, int id, int b);
    int Remove(int id);
    int ListGet(std::vector<T12> *out);
    ~CNvDiagnostics();
};
__asm__(".set _ZTV14CNvDiagnostics, 0x082a87f4");
__asm__(".set _ZTV14INvDiagnostics, 0x082a88cc");

__asm__(".global FUN_080bdee0\n.set FUN_080bdee0, _ZN14CNvDiagnosticsC2Ev\n"
        ".global FUN_080be8e0\n.set FUN_080be8e0, _ZN14CNvDiagnosticsC1Ev");

CNvDiagnostics::CNvDiagnostics() : count(0)
{
}
