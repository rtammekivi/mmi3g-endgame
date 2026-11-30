/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs4_Rep20_S_empty_rep_storageE=0x083805e8 */
#include "nv_tab.h"

__asm__(".set _ZNSt6vectorISsSaISsEE14_M_fill_insertEN9__gnu_cxx17__normal_iteratorIPSsS1_EEjRKSs, FUN_080c51a0");
template<> void VS::_M_fill_insert(VS::iterator pos, VS::size_type n, const std::string &x);

int nv_tab::Resize(int i, int n)
{
    fpm_lock l(lock);
    ent[i].v.resize(n);
    return 0;
}
__asm__(".global FUN_080c1380\n.set FUN_080c1380, _ZN6nv_tab6ResizeEii");
