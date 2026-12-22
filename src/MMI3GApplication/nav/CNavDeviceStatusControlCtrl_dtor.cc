/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceStatusControlCtrl=0x0940b194 _ZN27CNavDeviceStatusControlCtrlD1Ev=0x081bb8c0 _ZN27CNavDeviceStatusControlCtrlD0Ev=0x081bb7e0 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN26CSNCNavStatusControlClientD2Ev=0x081cd300 _ZN25CNavExDeviceStatusControlD1Ev=0x08e22010 _ZdlPv=0x0807e414 */
#include "CNavDeviceStatusControlCtrl.h"

CNavDeviceStatusControlCtrl::~CNavDeviceStatusControlCtrl()
{
    CNavDeviceStatusControlCtrl *self = this;
    m_fblock->unregisterNotification(self);
    m_fblock->unregisterClient(this);
    m_proxy->unregister(this);
    m_proxy->release();
}
