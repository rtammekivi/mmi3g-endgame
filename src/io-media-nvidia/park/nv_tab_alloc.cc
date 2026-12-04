/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: d_082c4fa4=0x082c4fa4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSsC1EPKcRKSaIcE=0x08045a74 _ZNSsC1ERKSs=0x080451c8 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
__asm__(".set _ZNSt6vectorISsSaISsEE5eraseEN9__gnu_cxx17__normal_iteratorIPSsS1_EES5_, FUN_080bdca0");
template<> VS::iterator VS::erase(VS::iterator first, VS::iterator last);

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct nv_ent {
    std::string name;
    VS v;
    int val;
    long used;
    int x24;
};

struct nv_tab {
    int x0;
    int count;
    nv_ent ent[32];
    char pad[20];
    char lock[16];
    int Free(int i);
    int Alloc(const char *name, int *out);
    int Set(int i, int k, const char *str);
};

int nv_tab::Alloc(const char *name, int *out)
{
    fpm_lock l(lock);
    for (unsigned i = 0; i < 32; i++) {
        if (!ent[i].used) {
            ent[i].used = 1;
            *out = i;
            ent[i].x24 = i;
            ent[i].name = name;
            count++;
            return 0;
        }
    }
    return 0x8000000a;
}
__asm__(".global FUN_080c10e0\n.set FUN_080c10e0, _ZN6nv_tab5AllocEPKcPi");
