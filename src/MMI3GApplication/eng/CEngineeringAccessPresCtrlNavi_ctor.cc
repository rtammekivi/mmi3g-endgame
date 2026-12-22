/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN14CSGNavListenerC2Ev=0x08108aec _ZN14CSGNavListenerD2Ev=0x08108b10 _ZN26CSPHMapEngineeringListenerC2Ev=0x09060e58 _ZN26CSPHMapEngineeringListenerD2Ev=0x09060e7c _ZN23CSPHNavDiagInfoListenerC2Ev=0x09069968 _ZN23CSPHNavDiagInfoListenerD2Ev=0x0906998c _ZN22CSPHNavigationListenerC2Ev=0x08714648 _ZN22CSPHNavigationListenerD2Ev=0x0871466c _ZN26CSPHTmcEngineeringListenerC2Ev=0x0906dc98 _ZN26CSPHTmcEngineeringListenerD2Ev=0x0906dcbc _ZTV30CEngineeringAccessPresCtrlNavi=0x096e1c4c _ZN30CEngineeringAccessPresCtrlNaviC1EP26CEngineeringAccessListener=0x08946470 _ZN30CEngineeringAccessPresCtrlNaviD1Ev=0x08946364 _ZN30CEngineeringAccessPresCtrlNaviD0Ev=0x08946208 */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const char sNavPresCtrl[] __asm__("s_096e1e48");
extern const char sNavDevCtrl[] __asm__("s_096e1e54");
extern const char sMapViewerPresCtrl[] __asm__("s_096e1e60");
extern const char sTMCPresCtrl[] __asm__("s_096e1e74");
extern const char sCpp[] __asm__("s_096e1d10");

CEngineeringAccessPresCtrlNavi::CEngineeringAccessPresCtrlNavi(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHNavigationProxyPtr(CSPHNavigationProxy::createProxy(sNavPresCtrl)),
      mSGNavProxyPtr(CSGNavProxy::createProxy(sNavDevCtrl)),
      mSPHNavDiagInfoProxyPtr(CSPHNavDiagInfoProxy::createProxy(sNavPresCtrl)),
      mSPHMapEngineeringProxyPtr(CSPHMapEngineeringProxy::createProxy(sMapViewerPresCtrl)),
      mSPHTmcEngineeringProxyPtr(CSPHTmcEngineeringProxy::createProxy(sTMCPresCtrl))
{
    if (mSPHNavigationProxyPtr == 0)
        hbAssertFailed(84, sCpp);
    if (mSGNavProxyPtr == 0)
        hbAssertFailed(85, sCpp);
    if (mSPHNavDiagInfoProxyPtr == 0)
        hbAssertFailed(86, sCpp);
    if (mSPHMapEngineeringProxyPtr == 0)
        hbAssertFailed(87, sCpp);
    if (mSPHTmcEngineeringProxyPtr == 0)
        hbAssertFailed(88, sCpp);
}

CEngineeringAccessPresCtrlNavi::~CEngineeringAccessPresCtrlNavi()
{
    unregisterNotifications();
    CSPHNavigationProxy::releaseProxy(sNavPresCtrl);
    CSGNavProxy::releaseProxy(sNavDevCtrl);
    CSPHNavDiagInfoProxy::releaseProxy(sNavPresCtrl);
    CSPHMapEngineeringProxy::releaseProxy(sMapViewerPresCtrl);
    CSPHTmcEngineeringProxy::releaseProxy(sTMCPresCtrl);
}
