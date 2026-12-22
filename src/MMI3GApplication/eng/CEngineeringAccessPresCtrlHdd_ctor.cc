/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN16CHddSmartRequestC1Ev=0x08931d44 _ZN18CHddMgrIntListenerC2Ev=0x0852ce94 _ZN18CSPDiagHddListenerC2Ev=0x0908108c _ZTV29CEngineeringAccessPresCtrlHdd=0x096d7ebc _ZN29CEngineeringAccessPresCtrlHddC1EP26CEngineeringAccessListener=0x08931dc0 */
#include "CEngineeringAccessPresCtrlHdd.h"

extern const char sDiagHdd[] __asm__("s_096d7f6c");
extern const char sHddMgrInt[] __asm__("s_096d7f74");
extern const char sCpp[] __asm__("s_096d7f48");

CEngineeringAccessPresCtrlHdd::CEngineeringAccessPresCtrlHdd(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPDiagHddProxyPtr(CSPDiagHddProxy::createProxy(sDiagHdd)),
      mHddMgrIntProxyPtr(CHddMgrIntProxy::createProxy(sHddMgrInt)),
      m_140(false),
      m_141(false),
      m_142(false),
      m_144(4),
      m_148(-1),
      m_152(0),
      m_156(0)
{
    if (mSPDiagHddProxyPtr == 0)
        hbAssertFailed(87, sCpp);
    if (mHddMgrIntProxyPtr == 0)
        hbAssertFailed(88, sCpp);
    registerNotifications();
}
