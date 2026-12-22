/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

int startSending(CMostProperty &prop, int interval, int count) __asm__("FUN_08c73800");

int CtemicphonemostdeviceCtrl::RespConferenceCall(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count)
{
    CPhoneConferenceCallProperty &prop = m_fblock->conferenceCall;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    int pending = 0;
    const int &pendingValue = pending;
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else if (((calls == 0) | (count == 0)) != 0) {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else if (msg == 0) {
        prop.setPending(pendingValue);
        for (unsigned i = 0; i < count; i++) {
            if (calls[i].m_multiparty == 0)
                prop.setMember(i, 0);
            else
                prop.setMember(i, 1);
        }
    } else if (msg->m_position == -1 || msg->m_opType == 17) {
        prop.setPending(pendingValue);
        for (unsigned i = 0; i < count; i++) {
            if (calls[i].m_multiparty == 0)
                prop.setMember(i, 0);
            else
                prop.setMember(i, 1);
        }
    } else if (msg->m_position >= 0 && (int)count > msg->m_position) {
        if (calls[msg->m_position].m_multiparty == 0)
            prop.setMember(msg->m_position, 0);
        else
            prop.setMember(msg->m_position, 1);
    } else {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.resize(count);
    prop.startSending(12, -1);
    return 0;
}
