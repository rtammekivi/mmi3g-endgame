/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nd_gthr_##x()
#include <string>
#include <vector>

typedef std::basic_string<unsigned short> nv_ustr;
template<> void nv_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
__asm__(".set _ZNSt6vectorIP6NvStr3SaIS1_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS1_S3_EES7_, FUN_080afc40");
__asm__(".global FUN_080acb80\n.set FUN_080acb80, _ZN10NvStr3ListD2Ev\n"
        ".global FUN_080ad0a0\n.set FUN_080ad0a0, _ZN10NvStr3ListD1Ev");

struct NvStr3 {
    nv_ustr a, b, c;
};

struct NvStr3List {
    std::vector<NvStr3 *> v;
    ~NvStr3List();
};

NvStr3List::~NvStr3List()
{
    for (std::vector<NvStr3 *>::iterator i = v.begin(); i != v.end(); ++i)
        delete *i;
    v.clear();
}
