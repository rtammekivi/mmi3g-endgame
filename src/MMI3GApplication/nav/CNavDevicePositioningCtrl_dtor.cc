/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV25CNavDevicePositioningCtrl=0x0940c3a4 _ZN25CNavDevicePositioningCtrlD1Ev=0x081c1330 _ZN25CNavDevicePositioningCtrlD0Ev=0x081c125c _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN24CSNCNavPositioningClientD2Ev=0x081d6db8 _ZN23CNavExDevicePositioningD1Ev=0x08e2451c _ZdlPv=0x0807e414 */
#include "CNavDevicePositioningCtrl.h"

CNavDevicePositioningCtrl::~CNavDevicePositioningCtrl()
{
    CNavDevicePositioningCtrl *self = this;
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
