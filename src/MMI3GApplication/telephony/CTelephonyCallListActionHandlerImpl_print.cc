/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListI19CTelCallInformationEC1ERKS1_=0x08732e9c _ZN8CTelListI19CTelCallInformationED1Ev=0x08732260 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZN8CTelListI16CTelCallDurationEC1ERKS1_=0x08732fec _ZN8CTelListI16CTelCallDurationED1Ev=0x087322b8 _ZNK8CTelListI16CTelCallDurationEixEi=0x0882c708 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d072e4 __asm__("d_09d072e4");
extern const char s_09706ed8[] __asm__("s_09706ed8");
extern const char s_09706ef8[] __asm__("s_09706ef8");
extern const char s_09706f18[] __asm__("s_09706f18");
extern const char s_09706f3c[] __asm__("s_09706f3c");
extern const char s_09706f60[] __asm__("s_09706f60");
extern const char s_09706f80[] __asm__("s_09706f80");
extern const char s_09706fa0[] __asm__("s_09706fa0");
extern const char s_09706fc8[] __asm__("s_09706fc8");
extern const char s_09706fe4[] __asm__("s_09706fe4");
extern const char s_09707004[] __asm__("s_09707004");
extern const char s_09707078[] __asm__("s_09707078");

void CTelephonyCallListActionHandlerImpl::printCallLists()
{
    CHBTrace trace(&d_09d072e4);
    CTelCallList calls(m_callList);
    CTelCallDurationList durations(m_phone->m_callDurations);
    int i;
    for (i = 0; i < calls.count(); i++) {
        CHBString state;
        switch (calls[i].m_state) {
        case CALLSTATE_IDLE:
            state = s_09706ed8;
            break;
        case CALLSTATE_RINGING:
            state = s_09706ef8;
            break;
        case CALLSTATE_DIALLING:
            state = s_09706f18;
            break;
        case CALLSTATE_ALERTING:
            state = s_09706f3c;
            break;
        case CALLSTATE_ACTIVE:
            state = s_09706f60;
            break;
        case CALLSTATE_HOLD:
            state = s_09706f80;
            break;
        case CALLSTATE_DISCONNECTING:
            state = s_09706fa0;
            break;
        }
        CHBString mpty;
        switch (calls[i].m_mpty) {
        case MPTY_SINGLE:
            mpty = s_09706fc8;
            break;
        case MPTY_CONFERENCE:
            mpty = s_09706fe4;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(s_09707004, i, calls[i].getId(), state.c_str(), calls[i].getNumber().c_str(),
                calls[i].getRemName().c_str(), mpty.c_str(), calls[i].getNameTempInvalid());
    }
    for (i = 0; i < durations.count(); i++)
        trace.info(s_09707078, i, durations[i].getId(), durations[i].getSeconds());
}
