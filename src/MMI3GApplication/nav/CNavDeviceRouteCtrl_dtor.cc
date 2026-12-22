/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CNavDeviceRouteCtrl=0x0940bb34 _ZN19CNavDeviceRouteCtrlD1Ev=0x081bfd48 _ZN19CNavDeviceRouteCtrlD0Ev=0x081bfc64 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN18CSNCNavRouteClientD2Ev=0x081d4434 _ZN17CNavExDeviceRouteD1Ev=0x08e239cc _ZN9CHBLoggerD1Ev=0x08df18ac _ZdlPv=0x0807e414 */
#include "CNavDeviceRouteCtrl.h"

CNavDeviceRouteCtrl::~CNavDeviceRouteCtrl()
{
    CNavDeviceRouteCtrl *self = this;
    m_fblock->unregisterClient(self);
    m_proxy->unregister(this);
    m_proxy->release();
}
