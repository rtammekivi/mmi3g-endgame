/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN32CNvNetDirectoryCreatePathRequestD1Ev=FUN_0827db00,_ZN32CNvNetDirectoryCreatePathRequestD0Ev=FUN_0827dc80,_ZN33CNvNetDirectoryCreatePathResponseD1Ev=FUN_0827de00,_ZN33CNvNetDirectoryCreatePathResponseD0Ev=FUN_0827de20,_ZN32CNvNetDirectoryDeletePathRequestD1Ev=FUN_0827de60,_ZN32CNvNetDirectoryDeletePathRequestD0Ev=FUN_0827dfe0,_ZN33CNvNetDirectoryDeletePathResponseD1Ev=FUN_0827e160,_ZN33CNvNetDirectoryDeletePathResponseD0Ev=FUN_0827e180 -lsda=FUN_0827db00=d_0837fa64,FUN_0827dc80=d_0837fa6a,FUN_0827de60=d_0837fa70,FUN_0827dfe0=d_0837fa76 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 _ZN30CNvNetDirectoryGenericResponseD2Ev=0x08276700 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include "nv_netdir_packets.h"

__asm__(".set _ZTV33CNvNetDirectoryCreatePathResponse, 0x082c1700 - 8");
__asm__(".set _ZTV33CNvNetDirectoryDeletePathResponse, 0x082c16c8 - 8");

ND_VTABLE(CNvNetDirectoryCreatePathRequest, 32)
ND_VTABLE(CNvNetDirectoryCreatePathResponse, 33)
ND_VTABLE(CNvNetDirectoryDeletePathRequest, 32)
ND_VTABLE(CNvNetDirectoryDeletePathResponse, 33)
