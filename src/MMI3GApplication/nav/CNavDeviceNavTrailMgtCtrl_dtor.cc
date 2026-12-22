/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV25CNavDeviceNavTrailMgtCtrl=0x0940d178 _ZN25CNavDeviceNavTrailMgtCtrlD1Ev=0x081c58e8 _ZN25CNavDeviceNavTrailMgtCtrlD0Ev=0x081c580c _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZdlPv=0x0807e414 _ZN24CSNCNavNavTrailMgtClientD2Ev=0x081dd8f8 _ZN23CNavExDeviceNavTrailMgtD1Ev=0x08e210b0 */
#include "CNavDeviceNavTrailMgtCtrl.h"

CNavDeviceNavTrailMgtCtrl::~CNavDeviceNavTrailMgtCtrl()
{
    CNavDeviceNavTrailMgtCtrl *self = this;
    onDisconnected();
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
