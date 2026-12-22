/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9SCallListC1Ev=0x08732240 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SCallListC1ERKS_=0x08732e9c _ZN9SCallListD1Ev=0x08732260 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN15SEntryIndexListC1ERKS_=0x0806c508 _ZN15SEntryIndexListD1Ev=0x0804d4b0 _ZN15SPhoneBookEntryC1ERKS_=0x0882e050 _ZN15SPhoneBookEntryD1Ev=0x0882c538 */
#include "CBthsHmiCtrlClass.h"
extern const CHBTraceInfo traceOnSetCradleState __asm__("d_09cfce48");
extern const char msgOnSetCradleState[] __asm__("s_0965c990");
extern const char msgCradleWrongState[] __asm__("s_0965c9b8");

int CBthsHmiCtrl::onSetCradleState(int state, int userData)
{
    CHBTrace trace(&traceOnSetCradleState);
    trace.info(msgOnSetCradleState, m_access.bthsId());
    switch (state) {
    case 2:
        sendCradleState(1);
        break;
    case 3:
        sendCradleState(2);
        break;
    default:
        if (m_access.api())
            m_access.api()->respSetCradleState(4, userData);
        trace.info(msgCradleWrongState);
        return 0;
    }
    SCallList calls;
    int callState;
    calls = m_stub.data().calls(callState);
    int active = 0;
    int i = 0;
    if (callState == 2) {
        for (; i < calls.count(); i++) {
            if (calls[i].m_state != 0 || calls[i].m_state != 5)
                active = 1;
        }
        if (active)
            releaseCalls(0);
    }
    if (m_access.api())
        m_access.api()->respSetCradleState(1, userData);
    return 1;
}

