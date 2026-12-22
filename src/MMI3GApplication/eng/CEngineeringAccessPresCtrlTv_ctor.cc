/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN19CSPHTVTunerListenerC2Ev=0x091c1da4 _ZTV28CEngineeringAccessPresCtrlTv=0x096e1500 _ZN28CEngineeringAccessPresCtrlTvC1EP26CEngineeringAccessListener=0x08945200 */
#include "CEngineeringAccessPresCtrlTv.h"

extern const char sTVTunerPresCtrl[] __asm__("s_096e1574");
extern const char sCpp[] __asm__("s_096e1550");

CEngineeringAccessPresCtrlTv::CEngineeringAccessPresCtrlTv(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHTVTunerProxyPtr(CSPHTVTunerProxy::createProxy(sTVTunerPresCtrl))
{
    if (mSPHTVTunerProxyPtr == 0)
        hbAssertFailed(44, sCpp);
    registerNotifications();
}
