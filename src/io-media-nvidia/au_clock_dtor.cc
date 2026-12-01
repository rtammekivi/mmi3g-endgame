/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN13CNvAvSyncBaseD2Ev=d_0837ad14,_ZN13CNvAvSyncBaseD1Ev=d_0837ad2c,_ZN13CNvAvSyncBaseD0Ev=d_0837ad44 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZTT13CNvAvSyncBase=0x082a6bdc */
#include <list>
#include <algorithm>
#include <vector>
extern const char nv_rc_expr[] __asm__("s_082a6a20");
extern const char nv_rc_fmt[] __asm__("s_082a6a44");
extern const char nv_rc_file[] __asm__("s_082a6a64");
extern const char avsync_base_name[] __asm__("s_082a6a84");
#include "au_clock_class.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV9INvAvSync, 0x082a6cc4 - 8");
__asm__(".set _ZTV11CNvSysClock, 0x082a6c20 - 8");
__asm__(".set _ZTV13CNvAvSyncBase, 0x082a6ab8 - 12");
__asm__(".set _ZTT13CNvAvSyncBase, 0x082a6be0 - 4");
__asm__(".set _ZN11CNvSysClockD1Ev, FUN_080b4540");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _Z14NvThreadingGetv, FUN_08162ee0");
__asm__(".set _Z12nv_make_heapIN9__gnu_cxx17__normal_iteratorIP4ev32St6vectorIS2_SaIS2_EEEE9ev32_lessEvT_S9_T0_, FUN_080b49c0");
__asm__(".set _Z12nv_make_heapIN9__gnu_cxx17__normal_iteratorIP4ev36St6vectorIS2_SaIS2_EEEE9ev36_lessEvT_S9_T0_, FUN_080b4a60");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK4ev32St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_080b5520");
__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK4ev36St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_080b5580");
__asm__(".set _ZNSt10_List_baseIP10INvPtmSinkSaIS1_EE7__clearEv, FUN_080b4b20");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN11CNvCmdQueueC1Ei, FUN_080b4720");
__asm__(".set _ZN11CNvCmdQueueD1Ev, FUN_080b4880");
__asm__(".set _ZN9CNvThread4StopEv, FUN_081680e0");
__asm__(".global FUN_080b1840\n.set FUN_080b1840, _ZN13CNvAvSyncBaseD2Ev\n"
        ".global FUN_080b1c80\n.set FUN_080b1c80, _ZN13CNvAvSyncBaseD1Ev\n"
        ".global FUN_080b20a0\n.set FUN_080b20a0, _ZN13CNvAvSyncBaseD0Ev");

CNvAvSyncBase::~CNvAvSyncBase()
{
    Stop();
}
