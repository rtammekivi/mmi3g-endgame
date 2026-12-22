/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CTriggerListC1ERKS_=0x08113928 _ZN12CTriggerListD1Ev=0x08111b6c */
#include "CPersistencePresCtrl.h"

static inline int triggerValue(int trigger)
{
    int missing = -(trigger == 0);
    return missing + 1;
}

void CIRCPresCtrl::onTriggersChanged()
{
    if (m_triggersValid == 0 && m_recorder->triggersValidity() == 2) {
        CTriggerList triggers(m_recorder->triggers());
        m_stub->responseReadInt(5, 0x10001LL, triggerValue(triggers.at(1)), 0);
        m_stub->responseReadInt(5, 0x10002LL, triggerValue(triggers.at(2)), 0);
        m_stub->responseReadInt(5, 0x10003LL, triggerValue(triggers.at(3)), 0);
        m_stub->responseReadInt(5, 0x10004LL, triggerValue(triggers.at(4)), 0);
        m_stub->responseReadInt(5, 0x10005LL, triggerValue(triggers.at(5)), 0);
        m_stub->responseReadInt(5, 0x10006LL, triggerValue(triggers.at(6)), 0);
        m_stub->responseReadInt(5, 0x10007LL, triggerValue(triggers.at(7)), 0);
        m_stub->responseReadInt(5, 0x10008LL, triggerValue(triggers.at(8)), 0);
        m_stub->responseReadInt(5, 0x10009LL, triggerValue(triggers.at(9)), 0);
        m_stub->responseReadInt(5, 0x1000aLL, triggerValue(triggers.at(10)), 0);
        m_stub->responseReadInt(5, 0x1000bLL, triggerValue(triggers.at(11)), 0);
        m_stub->responseReadInt(5, 0x1000cLL, triggerValue(triggers.at(12)), 0);
        m_stub->responseReadInt(5, 0x1000dLL, triggerValue(triggers.at(13)), 0);
        m_stub->responseReadInt(5, 0x1000eLL, triggerValue(triggers.at(14)), 0);
        m_stub->responseReadInt(5, 0x1000fLL, triggerValue(triggers.at(15)), 0);
        m_stub->responseReadInt(5, 0x1003dLL, triggerValue(triggers.at(61)), 0);
        m_stub->responseReadInt(5, 0x1003eLL, triggerValue(triggers.at(62)), 0);
        m_stub->responseReadInt(5, 0x1003fLL, triggerValue(triggers.at(63)), 0);
        m_triggersValid = 1;
    }
}
