/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN27CNvNetDirectoryBasicCommandD1Ev=FUN_082797a0,_ZN27CNvNetDirectoryBasicCommandD0Ev=FUN_08279920 -lsda=FUN_082797a0=d_0837f97c,FUN_08279920=d_0837f982 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nd_gthr_##x()
#include <string>
#include <new>

typedef std::basic_string<unsigned short> nd_ustr;
template<> void nd_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();

__asm__(".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV27CNvNetDirectoryBasicCommand, 0x082c1930 - 12");

struct INvSerializer {
    virtual void s0() = 0;
    virtual ~INvSerializer() {}
};

struct INvNetDirectoryPacket {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct nd_vb {
};
struct CNvNetDirectoryBasicCommand : INvNetDirectoryPacket, virtual nd_vb {
    nd_ustr name;
    struct Ser : INvSerializer {
        void s0() {}
        ~Ser() {}
    } ser;
    void p0() {}
    void p1() {}
    void p2() {}
};

template <int N> void nd_mk(void *p) { new (p) CNvNetDirectoryBasicCommand; }
template void nd_mk<0>(void *);
