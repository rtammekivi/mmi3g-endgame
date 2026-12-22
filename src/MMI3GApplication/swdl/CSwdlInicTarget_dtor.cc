/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlInicTargetD0Ev=0x086d0e74 _ZN15CSwdlInicTargetD1Ev=0x086d0d3c _ZTV15CSwdlInicTarget=0x095c982c _ZN18CSwdlDevCtrlClientD2Ev=0x086d1ab4 _ZN17CSwdlInicProgressD1Ev=0x086ed054 _ZN15CSwdlTargetBaseD2Ev=0x086b26f4 _ZN18CSwdlDeviceVersionD1Ev=0x086e5bfc */
#include "CSwdlInicTarget.h"

CSwdlInicTarget::~CSwdlInicTarget()
{
    if (m_worker) {
        m_worker->release();
        m_worker = 0;
    }
}
