/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CEngineeringAccessPresCtrl.h"

void CEngineeringAccessPresCtrlBase::abortBusy(const EngKey event)
{
    for (;;) {
        signed char index = m_pending.find(event);
        if (index == -1)
            break;
        EngRequest request = m_pending.at(index);
        m_pending.remove(index);
        abortRequest(request, ENG_BUSY);
    }
}

void CEngineeringAccessPresCtrlBase::abortFailed(const EngKey event)
{
    for (;;) {
        signed char index = m_pending.find(event);
        if (index == -1)
            break;
        EngRequest request = m_pending.at(index);
        m_pending.remove(index);
        abortRequest(request, ENG_TRANSACTION_FAILED);
    }
}
