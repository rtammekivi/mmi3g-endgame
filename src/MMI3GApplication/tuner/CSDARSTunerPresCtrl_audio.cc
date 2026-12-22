/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CSDARSTunerPresCtrl.h"

void CSDARSTunerPresCtrl::processAudioManagementEvent(const CNotificationEvent &event)
{
    if (event.m_id == 0xc0000005) {
        registerAudioSources();
    } else if (event.m_id == 0x80000000) {
        if (m_audioPending == 1) {
            int state;
            const int &source = m_audioManagement->connectionSource(state);
            if (state == 2 && source == 16)
                m_audioManagement->responseConnection(16, 0);
            m_audioPending = 0;
        }
    }
}
