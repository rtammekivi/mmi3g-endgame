/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memcmp=0x08045828 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSsC1ERKSs=0x080451c8 __movstr_i4_odd=0x0804527c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fq_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fq_gthr_##x()
#include <map>
#include <string>

struct fq_val {
    int w[71];
};

typedef std::pair<const std::string, fq_val> fq_pair;
typedef std::_Rb_tree<std::string, fq_pair, std::_Select1st<fq_pair>, std::less<std::string>, std::allocator<fq_pair> > fq_tree_base;

struct fq_tree : fq_tree_base {
    void erase_(_Link_type x) __asm__("FUN_08197da0");
};

void fq_tree:: erase_(_Link_type __x)
{
    while (__x != 0) {
        erase_(_S_right(__x));
        _Link_type __y = _S_left(__x);
        destroy_node(__x);
        __x = __y;
    }
}
