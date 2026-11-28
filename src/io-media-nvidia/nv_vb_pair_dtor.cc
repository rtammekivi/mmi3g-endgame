/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN7ha_pairIiED2Ev=FUN_08245c40 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ha_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ha_gthr_##x()
#include <string>

template<class T> struct ha_pair {
    std::string a;
    std::string b;
    ~ha_pair();
};

template<class T> ha_pair<T>::~ha_pair() {}

template<class T> struct ha_sub : ha_pair<T> {
    ~ha_sub();
};

template<class T> ha_sub<T>::~ha_sub() {}

template ha_sub<int>::~ha_sub();

__asm__(".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n");
