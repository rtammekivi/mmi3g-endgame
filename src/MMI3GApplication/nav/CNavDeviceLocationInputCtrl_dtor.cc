/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceLocationInputCtrl=0x0940c65c _ZN27CNavDeviceLocationInputCtrlD1Ev=0x081c2d20 _ZN27CNavDeviceLocationInputCtrlD0Ev=0x081c2c3c _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN26CSNCNavLocationInputClientD2Ev=0x081d90e4 _ZN25CNavExDeviceLocationInputD1Ev=0x08e26184 _ZN9CHBLoggerD1Ev=0x08df18ac _ZdlPv=0x0807e414 */
#include "CNavDeviceLocationInputCtrl.h"

CNavDeviceLocationInputCtrl::~CNavDeviceLocationInputCtrl()
{
    CNavDeviceLocationInputCtrl *self = this;
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
