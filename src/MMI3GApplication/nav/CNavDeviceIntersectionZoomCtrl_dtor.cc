/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV30CNavDeviceIntersectionZoomCtrl=0x0940ccac _ZN30CNavDeviceIntersectionZoomCtrlD1Ev=0x081c38e0 _ZN30CNavDeviceIntersectionZoomCtrlD0Ev=0x081c3814 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZdlPv=0x0807e414 _ZN29CSNCNavIntersectionZoomClientD2Ev=0x081dc48c */
#include "CNavDeviceIntersectionZoomCtrl.h"

CNavDeviceIntersectionZoomCtrl::~CNavDeviceIntersectionZoomCtrl()
{
    CNavDeviceIntersectionZoomCtrl *self = this;
    m_fblock->unregisterNotification(self);
    m_fblock->unregisterClient(this);
    m_proxy->unregister(this);
    m_proxy->release();
}
