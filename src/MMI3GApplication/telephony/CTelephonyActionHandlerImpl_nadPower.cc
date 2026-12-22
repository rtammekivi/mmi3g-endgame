/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */

#include "CTelephonyActionHandlerImpl.h"



void CTelephonyActionHandlerImpl::checkNadPowerOn()
{
    int validity = m_phone->m_nad.getStatus()->m_powerStatusValidity;
    int powerStatus = m_phone->m_nad.getStatus()->getPowerStatus();
    int on = validity == VALIDITY_VALID && powerStatus == POWER_ON;
    if (on)
        m_phone->m_phoneFSM->switchState(EVENT_NAD_POWER_ON);
    else
        m_phone->m_phoneFSM->switchState(EVENT_NAD_POWER_NOT_ON);
}
