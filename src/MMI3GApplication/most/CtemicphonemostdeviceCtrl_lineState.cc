/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char lineStateWaiting[] __asm__("s_097260d4");
extern const char lineStateHeld[] __asm__("s_09726114");
extern const char lineStateNone[] __asm__("s_09726148");

int CtemicphonemostdeviceCtrl::RespLineState(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count, int &active)
{
    int handled = 0;
    CPhoneLineStateProperty &prop = m_fblock->lineState;
    CMostPayload payload;
    int state = 0;
    unsigned i = 0;
    int search = 1;
    CHBTrace trace(&phoneTrace);
    active = 0;
    int opType = getErrorCode(result);
    if (((opType != 0) | (calls == 0)) != 0) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
        handled = 1;
    } else {
        prop.setPending(0);
        for (; i < count && search == 1; i++) {
            if (calls[i].m_state == 0) {
                if (calls[i].m_line == 1) {
                    trace.info(lineStateWaiting);
                    search = 0;
                    state = 2;
                } else if ((unsigned)(calls[i].m_line - 3) <= 1) {
                    trace.info(lineStateHeld);
                    search = 0;
                    state = 1;
                }
            }
        }
        if (search == 1)
            trace.info(lineStateNone);
        prop.setState(state);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    if (state)
        active = 1;
    return handled;
}
