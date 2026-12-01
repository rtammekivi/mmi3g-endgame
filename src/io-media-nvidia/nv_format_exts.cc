/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: d_082c4fa4=0x082c4fa4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSsC1EPKcRKSaIcE=0x08045a74 _ZNSsC1ERKSs=0x080451c8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
__asm__(".set _ZNSt6vectorISsSaISsEE5eraseEN9__gnu_cxx17__normal_iteratorIPSsS1_EES5_, FUN_080bdca0");
__asm__(".set _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs, FUN_080bd3e0");
template<> VS::iterator VS::erase(VS::iterator first, VS::iterator last);
extern template void VS::_M_insert_aux(VS::iterator, const std::string &);

struct nv_format {
    const char *ext;
    int fmt;
    unsigned caps;
};

extern const nv_format nv_formats[60] __asm__("d_082c4fa4");

int nv_format_exts(unsigned caps, VS *v) __asm__("FUN_080bbc00");
int nv_format_exts(unsigned caps, VS *v)
{
    unsigned i;

    v->clear();
    for (i = 0; i < 60; i++)
        if (nv_formats[i].caps & caps)
            v->push_back(nv_formats[i].ext);
    return 0;
}
