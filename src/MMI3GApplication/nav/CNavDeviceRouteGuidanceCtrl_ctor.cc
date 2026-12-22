/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceRouteGuidanceCtrl=0x0940b80c _ZN27CNavDeviceRouteGuidanceCtrlC1Ei=0x081be0e8 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN26CSNCNavRouteGuidanceClientC2Ev=0x081d188c _ZN25CNavExDeviceRouteGuidanceC1Ei=0x08e22e3c */
#include "CNavDeviceRouteGuidanceCtrl.h"

extern const char proxyName[] __asm__("s_0940ba54");
extern const unsigned notificationUpdateIds[] __asm__("d_0940b880");
extern const unsigned responseUpdateIds[] __asm__("d_0940b86c");

CNavDeviceRouteGuidanceCtrl::CNavDeviceRouteGuidanceCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavRouteGuidanceProxy(proxyName)), m_device(instance)
{
    updateTurnList();
    handleRouteInfoEx();
    handleDestinationInfo();
    handleWaypointInfo();
    updateTrafficOffset();
    updateLaneInfo();
    updateTollInfo();
    for (int i = 0; i < 21; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 5; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
