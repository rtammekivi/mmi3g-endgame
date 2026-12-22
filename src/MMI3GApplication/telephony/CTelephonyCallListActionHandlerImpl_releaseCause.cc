/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK8CTelListIiEixEi=0x08073230 _ZN8CTelListI19CTelCallInformationEC1ERKS1_=0x08732e9c _ZN8CTelListI19CTelCallInformationED1Ev=0x08732260 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZNK8CTelListI15TelReleaseCauseEixEi=0x084c31a8 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07254 __asm__("d_09d07254");

void CTelephonyCallListActionHandlerImpl::processCallListReleaseCause()
{
    CHBTrace trace(&d_09d07254);
    CTelCallList calls(m_callList);
    int id = -1;
    for (int i = 0; i < calls.count(); i++) {
        if (calls[i].m_state == CALLSTATE_DISCONNECTING)
            id = calls[i].m_id;
    }
    for (int i = 0; i < m_ids.count(); i++) {
        if (m_ids[i] == id) {
            switch (m_releaseCauses[i]) {
            case RELEASE_BUSY:
                saveLastDisconnectReason(DREASON_NUMBER_BUSY);
                break;
            case RELEASE_NO_CARRIER:
                saveLastDisconnectReason(DREASON_NOLINE);
                break;
            case RELEASE_NO_ANSWER:
                saveLastDisconnectReason(DREASON_USER_NOT_RESPONDING);
                break;
            case RELEASE_DELAYED:
                saveLastDisconnectReason(DREASON_NUMBER_TEMP_FORBIDDEN);
                break;
            case RELEASE_BLACKLISTED:
                saveLastDisconnectReason(DREASON_NUMBER_TEMP_FORBIDDEN);
                break;
            default:
                saveLastDisconnectReason(DREASON_NORMAL);
                break;
            }
        }
    }
    switchState(SENDING_CALLLIST);
}
