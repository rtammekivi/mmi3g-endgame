/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 */
#include "nv_diag.h"

__asm__(".global FUN_080bf2e0\n.set FUN_080bf2e0, _ZN14CNvDiagnosticsD2Ev\n"
        ".global FUN_080bfce0\n.set FUN_080bfce0, _ZN14CNvDiagnosticsD1Ev\n"
        ".global FUN_080c06e0\n.set FUN_080c06e0, _ZN14CNvDiagnosticsD0Ev");

CNvDiagnostics::~CNvDiagnostics()
{
}
