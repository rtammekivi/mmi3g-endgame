/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV24CNavDeviceSourceSinkCtrl=0x0940cf88 _ZN24CNavDeviceSourceSinkCtrlC1Ei=0x081c4a18 _ZN24CNavDeviceSourceSinkCtrlD1Ev=0x081c4984 _ZN24CNavDeviceSourceSinkCtrlD0Ev=0x081c48d0 _ZN24CNavDeviceSourceSinkCtrl12processEventERK10CMostEvent=0x081c3f24 _ZN9CHBObjectD2Ev=0x080753b4 _ZN23CMostNotificationClientD2Ev=0x08c55ed0 _ZN16CMostEventClientD2Ev=0x08182f1c _ZN17CNavSyncSourceMapD1Ev=0x081c4144 _ZN20CNavSyncDeviceConfigD1Ev=0x081c4cac _ZN11CSyncDeviceD1Ev=0x081c4840 _ZdlPv=0x0807e414 */
#include "CNavDeviceSourceSinkCtrl.h"

CNavDeviceSourceSinkCtrl::~CNavDeviceSourceSinkCtrl()
{
    CNavDeviceSourceSinkCtrl *self = this;
    m_fblock->unregisterClient(self);
}
