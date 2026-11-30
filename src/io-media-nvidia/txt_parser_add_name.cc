/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int tpe_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) tpe_gthr_##x()
#include <vector>
#include <string>

typedef std::basic_string<unsigned short> tpe_ustr;
template<> void tpe_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> tpe_ustr::size_type tpe_ustr::_S_empty_rep_storage[4];

struct tpe_str {
    tpe_ustr s;
    tpe_str() {}
    tpe_str(const tpe_str &o, int n = -1);
    tpe_str &from_utf8(const char *c) __asm__("FUN_080b7640");
};

typedef std::vector<tpe_str> tpe_vec;
template<> void tpe_vec::_M_insert_aux(tpe_vec::iterator, const tpe_str &);

struct tpe_events {
    void *vt;
    tpe_vec *v;
};

int tpe_add_name(tpe_events *e, const char *name) __asm__("FUN_08272000");
int tpe_add_name(tpe_events *e, const char *name)
{
    e->v->push_back(tpe_str().from_utf8(name));
    return 0;
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZN7tpe_strC1ERKS_i, FUN_080b7040\n"
        ".set _ZNSt6vectorI7tpe_strSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_08272be0");
