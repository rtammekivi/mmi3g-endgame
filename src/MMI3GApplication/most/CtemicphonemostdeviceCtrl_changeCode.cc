/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char changeCodeCalled[] __asm__("s_09725924");
extern const char codeSeparator[] __asm__("s_09725960");
extern const char noCode[] __asm__("s_097256b4");

void CtemicphonemostdeviceCtrl::onChangeCode(Ctemicphoneapi *const api, const CMostMessage &msg)
{
    int request = msg.m_opType;
    CPhoneChangeCodeProperty &prop = m_fblock->changeCode;
    CPhoneLockStateProperty &lockState = m_fblock->lockState;
    CHBString oldCode;
    CHBString newCode;
    CHBString codes;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    int ok = 1;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6: {
        oldCode = prop.oldCode();
        newCode = prop.newCode();
        ok = 0;
        int type = prop.type();
        trace.info(changeCodeCalled, oldCode.c_str(), newCode.c_str());
        switch (type) {
        case 1:
            if (lockState.state() == 9 && m_code.length()) {
                codes = m_code + CHBString(codeSeparator) + oldCode;
                m_code = CHBString(noCode);
                ok = api->onUnlock(handle, 3, codes);
            }
            break;
        case 2:
            if (lockState.state() == 10 && m_code.length()) {
                codes = m_code + CHBString(codeSeparator) + oldCode;
                m_code = CHBString(noCode);
                ok = api->onUnlock(handle, 4, codes);
            }
            break;
        }
        break;
    }
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (!ok) {
        opType = 32;
        payload = getErrorInfo(5);
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}
