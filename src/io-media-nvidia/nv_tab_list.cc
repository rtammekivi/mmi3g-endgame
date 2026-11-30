/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSsC1ERKSs=0x080451c8 _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEEPSsET0_T_SA_S9_12__false_type=0x080c58c0 */
#include "nv_tab.h"

struct T20 {
    std::string s;
    VS v;
    int a;
};
typedef std::vector<T20> V20;

__asm__(".set _ZNSt6vectorI3T20SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_080c23a0");
__asm__(".set _ZNSt6vectorI3T20SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_080c32a0");
__asm__(".set _ZNSt14__simple_allocISsSt24__default_alloc_templateILb1ELi0EEE8allocateEj, FUN_080c2e60");
namespace std {
extern template std::string *__uninitialized_copy_aux(VS::const_iterator, VS::const_iterator, std::string *, __false_type);
extern template class __simple_alloc<std::string, __default_alloc_template<true, 0> >;
}
template<> V20::iterator V20::erase(V20::iterator first, V20::iterator last);
template<> void V20::_M_insert_aux(V20::iterator pos, const T20 &x);

int nv_tab::List(V20 *out)
{
    fpm_lock l(lock);
    out->clear();
    for (unsigned i = 0; i < 32; i++)
        if (ent[i].used)
            out->push_back(reinterpret_cast<T20 &>(ent[i]));
    return 0;
}
__asm__(".global FUN_080c18c0\n.set FUN_080c18c0, _ZN6nv_tab4ListEPSt6vectorI3T20SaIS1_EE");
