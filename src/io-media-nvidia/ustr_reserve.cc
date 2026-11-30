/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -lsda=_ZNSbItSt11char_traitsItESaItEE7reserveEj=d_0837af51 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_length_errorPKc=0x08045468 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> unsigned short *ustr::_Rep::_M_clone(const std::allocator<unsigned short> &a, size_type res);
extern const char s_reserve[] __asm__("s_082a6d88");

template<> void ustr::reserve(size_type res)
{
    if (res > this->capacity() || _M_rep()->_M_is_shared()) {
        if (res > this->max_size())
            std::__throw_length_error(s_reserve);
        if (res < this->size())
            res = this->size();
        allocator_type a = get_allocator();
        unsigned short *tmp = _M_rep()->_M_clone(a, res - this->size());
        _M_rep()->_M_dispose(a);
        _M_data(tmp);
    }
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep8_M_cloneERKS1_j, FUN_080bb000\n"
        ".global FUN_080bab80\n.set FUN_080bab80, _ZNSbItSt11char_traitsItESaItEE7reserveEj");
