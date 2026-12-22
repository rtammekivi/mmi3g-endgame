/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN29CSPProfMgrEngineeringListenerC2Ev=0x091d3208 _ZTV37CEngineeringAccessPresCtrlAddressbook=0x096da874 _ZN37CEngineeringAccessPresCtrlAddressbookC1EP26CEngineeringAccessListener=0x089382bc */
#include "CEngineeringAccessPresCtrlAddressbook.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d048c4");
extern const char sProfileManagerPresCtrl[] __asm__("s_096da8c0");
extern const char sMProfileManagerEngineeringProxyPtrConstructorMProfileManagerEngineeringProxyPtrIsNull[] __asm__("s_096da8d8");
extern const char sCpp[] __asm__("s_096da93c");

CEngineeringAccessPresCtrlAddressbook::CEngineeringAccessPresCtrlAddressbook(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPProfMgrEngineeringProxyPtr(CSPProfMgrEngineeringProxy::createProxy(sProfileManagerPresCtrl))
{
    CHBTrace trace(&traceCtor);
    if (mSPProfMgrEngineeringProxyPtr == 0)
        trace.error(sMProfileManagerEngineeringProxyPtrConstructorMProfileManagerEngineeringProxyPtrIsNull);
    if (mSPProfMgrEngineeringProxyPtr == 0)
        hbAssertFailed(47, sCpp);
}
