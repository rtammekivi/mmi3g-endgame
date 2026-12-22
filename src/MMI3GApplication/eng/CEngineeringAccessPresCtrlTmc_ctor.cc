/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN28CSPHTmcEngineeringClientBaseC2EPv=0x0906cd00 _ZN28CSPHTmcEngineeringClientBaseD2Ev=0x0906cd6c _ZN21CSGTmcCmdCtrlListenerC2Ev=0x080f33e8 _ZN21CSGTmcCmdCtrlListenerD2Ev=0x080f340c _ZN20CSNCTMCTunerListenerC2Ev=0x08e4ad38 _ZN20CSNCTMCTunerListenerD2Ev=0x08e4ad5c _ZN15CSPHTmcListenerC2Ev=0x0906bf1c _ZN15CSPHTmcListenerD2Ev=0x0906bf40 _ZTV29CEngineeringAccessPresCtrlTmc=0x096dd210 _ZN29CEngineeringAccessPresCtrlTmcC1EP26CEngineeringAccessListener=0x0893c938 _ZN29CEngineeringAccessPresCtrlTmcD1Ev=0x0893cc48 _ZN29CEngineeringAccessPresCtrlTmcD0Ev=0x0893cb00 */
#include "CEngineeringAccessPresCtrlTmc.h"

extern const char sCpp[] __asm__("s_096dd348");

extern char *sTmcPresCtrl __asm__("d_09a503bc");
extern const char *const sTmcDataCtrl __asm__("d_09a503b8");
extern const char *const sTmcTunerDevController __asm__("d_09a503b4");

CEngineeringAccessPresCtrlTmc::CEngineeringAccessPresCtrlTmc(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      CSPHTmcEngineeringClientBase(sTmcPresCtrl),
      mSPHTmcProxyPtr(CSPHTmcProxy::createProxy(sTmcPresCtrl)),
      mSGTmcCmdCtrlProxyPtr(CSGTmcCmdCtrlProxy::createProxy(sTmcDataCtrl)),
      mSNCTMCTunerProxyPtr(CSNCTMCTunerProxy::createProxy(sTmcTunerDevController))
{
    if (mSPHTmcProxyPtr == 0)
        hbAssertFailed(68, sCpp);
    if (mSGTmcCmdCtrlProxyPtr == 0)
        hbAssertFailed(69, sCpp);
    if (mSNCTMCTunerProxyPtr == 0)
        hbAssertFailed(70, sCpp);
    registerNotifications();
}

CEngineeringAccessPresCtrlTmc::~CEngineeringAccessPresCtrlTmc()
{
    unregisterNotifications();
    if (mSNCTMCTunerProxyPtr)
        CSPHTmcProxy::releaseProxy(sTmcPresCtrl);
    if (mSGTmcCmdCtrlProxyPtr)
        CSGTmcCmdCtrlProxy::releaseProxy(sTmcDataCtrl);
    if (mSNCTMCTunerProxyPtr)
        CSNCTMCTunerProxy::releaseProxy(sTmcTunerDevController);
}
