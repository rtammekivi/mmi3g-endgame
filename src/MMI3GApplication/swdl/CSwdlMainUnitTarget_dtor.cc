/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN19CSwdlMainUnitTargetD0Ev=0x086d4628 _ZN19CSwdlMainUnitTargetD1Ev=0x086d4794 _ZTV19CSwdlMainUnitTarget=0x095ca580 _ZN23CSPSwdlDevCtrlClientJobD2Ev=0x086c0778 _ZN15CSwdlTargetBaseD2Ev=0x086b26f4 _ZN17CSwdlUpdateStatusD1Ev=0x086d281c _ZN14CSwdlImageListD1Ev=0x08643568 */
#include "CSwdlMainUnitTarget.h"

CSwdlMainUnitTarget::~CSwdlMainUnitTarget()
{
    setNotification(0xc0000008, 0);
    if (m_worker) {
        m_worker->release();
        m_worker = 0;
    }
}
