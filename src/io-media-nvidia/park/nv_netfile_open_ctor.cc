/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZN30CNvNetDirectoryGenericResponseD2Ev=0x08276700 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include "../nv_netdir_packets.h"

__asm__(".set _ZTV16INvNetFilePacket, 0x082c2358 - 8");

struct INvNetFilePacket {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileOpenCommand : INvNetFilePacket {
    nd_ustr m_path;
    unsigned m_access;
    unsigned m_share;
    unsigned m_create;
    CNvBinarySerializer m_ser;
    CNvNetFileOpenCommand();
    void p0();
    void p1();
    void p2();
    ~CNvNetFileOpenCommand();
};

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, 0x083807e8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 12");
__asm__(".set _ZTV21CNvNetFileOpenCommand, 0x082c2144 - 8");

CNvNetFileOpenCommand::CNvNetFileOpenCommand()
{
    m_create = 0x200;
}

CNvNetFileOpenCommand::~CNvNetFileOpenCommand()
{
}
