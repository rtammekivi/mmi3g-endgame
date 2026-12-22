/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceRouteGuidanceCtrl=0x0940b80c _ZN27CNavDeviceRouteGuidanceCtrlD1Ev=0x081be044 _ZN27CNavDeviceRouteGuidanceCtrlD0Ev=0x081bdf70 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN26CSNCNavRouteGuidanceClientD2Ev=0x081d18b0 _ZN25CNavExDeviceRouteGuidanceD1Ev=0x08e22d94 _ZdlPv=0x0807e414 */
#include "CNavDeviceRouteGuidanceCtrl.h"

CNavDeviceRouteGuidanceCtrl::~CNavDeviceRouteGuidanceCtrl()
{
    CNavDeviceRouteGuidanceCtrl *self = this;
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
