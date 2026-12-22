/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN29CHBLogDevRemoteAccessListenerC2Ev=0x080b44a4 _ZN28CHBMOSTServiceBrokerListenerC2Ev=0x0808adb8 _ZTV35CEngineeringAccessPresCtrlRadioUnit=0x096e3aac _ZN35CEngineeringAccessPresCtrlRadioUnitC1EP26CEngineeringAccessListener=0x0894bd80 */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const char sMOSTServiceBroker[] __asm__("s_096e418c");

CEngineeringAccessPresCtrlRadioUnit::CEngineeringAccessPresCtrlRadioUnit(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      m_remoteAccess(0),
      mHBMOSTServiceBrokerProxyPtr(CHBMOSTServiceBrokerProxy::createProxy(sMOSTServiceBroker)),
      m_connected(0)
{
    registerNotifications();
}
