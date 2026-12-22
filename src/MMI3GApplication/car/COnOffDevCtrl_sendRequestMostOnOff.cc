/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "COnOffDevCtrl.h"

void COnOffDevCtrl::sendRequestMostOnOff(int v)
{
    if (m_requestMostOnOff != v) {
        if (m_ipcState.dirty)
            sendIPCData();
        m_requestMostOnOff = v;
        m_ipcState.dirty = 1;
    }
}
