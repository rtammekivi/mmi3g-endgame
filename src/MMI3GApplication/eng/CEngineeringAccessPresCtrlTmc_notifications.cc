/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CEngineeringAccessPresCtrlTmc.h"

void CEngineeringAccessPresCtrlTmc::unregisterNotifications()
{
    if (mSPHTmcProxyPtr)
        mSPHTmcProxyPtr->removeNotification(this);
    if (mSGTmcCmdCtrlProxyPtr)
        mSGTmcCmdCtrlProxyPtr->removeNotification(this);
    if (mSNCTMCTunerProxyPtr)
        mSNCTMCTunerProxyPtr->removeNotification(this);
}
