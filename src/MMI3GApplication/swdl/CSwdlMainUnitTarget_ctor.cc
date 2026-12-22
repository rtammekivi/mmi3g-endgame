/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN19CSwdlMainUnitTargetC1ERK9CHBStringS2_=0x086d4884 _ZTV19CSwdlMainUnitTarget=0x095ca580 _ZN23CSPSwdlDevCtrlClientJobC2EPKc=0x086c070c _ZN15CSwdlTargetBaseC2ERK9CHBStringiiii=0x086b2828 _ZN17CSwdlUpdateStatusC1Ev=0x086d2f84 _ZN14CSwdlImageListC1Ev=0x086cfdfc */
#include "CSwdlMainUnitTarget.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_createTrace __asm__("d_09ce55f8");
extern const char s_presCtrl[] __asm__("s_095ca898");
extern const char s_createClient[] __asm__("s_095ca8b4");

CSwdlMainUnitTarget::CSwdlMainUnitTarget(const CHBString &name, const CHBString &client)
    : CSwdlTargetBase(client, 0, 0, 0, 512), CSPSwdlDevCtrlClientJob(s_presCtrl), m_worker(0), m_name(name)
{
    CHBTrace trace(&s_createTrace);
    if (trace.isEnabled(64))
        trace.debug(s_createClient, client.c_str(), name.c_str());
    setNotification(0xc0000008, 1);
    readVersions(0);
    setReady(0);
}
