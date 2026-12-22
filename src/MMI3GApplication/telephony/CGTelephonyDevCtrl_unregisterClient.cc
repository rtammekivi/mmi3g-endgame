/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGTelephonyDevCtrl.h"

void CGTelephonyDevCtrl::unregisterClient()
{
    m_client.truncate(0);
    if (m_fsm)
        m_fsm->clearClient();
}
