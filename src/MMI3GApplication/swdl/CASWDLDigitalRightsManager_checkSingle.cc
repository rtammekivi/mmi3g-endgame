/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLDigitalRightsManager.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_checkSingleTrace __asm__("d_09ce4884");

void CASWDLDigitalRightsManager::checkSingle(const unsigned &id)
{
    CHBTrace trace(&s_checkSingleTrace);
    m_checkSingle = 1;
    m_checkedId = id;
    if (m_timer.isActive()) {
        m_restart = 1;
        m_timer.stop();
    }
    startThread(0);
}
