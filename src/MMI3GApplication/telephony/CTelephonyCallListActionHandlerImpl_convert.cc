/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CTelCallInformationC1Ev=0x0907b8c4 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d072f0 __asm__("d_09d072f0");
extern const char s_097060f0[] __asm__("s_097060f0");
extern const char s_09706110[] __asm__("s_09706110");
extern const char s_09706124[] __asm__("s_09706124");
extern const char s_09706154[] __asm__("s_09706154");
extern const char s_09706188[] __asm__("s_09706188");
extern const char s_097061bc[] __asm__("s_097061bc");
extern const char s_097061f0[] __asm__("s_097061f0");
extern const char s_09706224[] __asm__("s_09706224");
extern const char s_09706254[] __asm__("s_09706254");
extern const char s_09706280[] __asm__("s_09706280");
extern const char s_097062b0[] __asm__("s_097062b0");
extern const char s_097062c8[] __asm__("s_097062c8");
extern const char s_097062fc[] __asm__("s_097062fc");
extern const char s_09706330[] __asm__("s_09706330");
extern const char s_09706360[] __asm__("s_09706360");
extern const char s_09706394[] __asm__("s_09706394");
extern const char s_097063b4[] __asm__("s_097063b4");
extern const char s_097063b8[] __asm__("s_097063b8");
extern const char s_09706408[] __asm__("s_09706408");
extern const char s_09706454[] __asm__("s_09706454");

CTelCallInformation CTelephonyCallListActionHandlerImpl::convertCallInformation(int id, int state, int callType, int mpty, CHBString number,
    int numberType, CHBString name)
{
    CHBTrace trace(&d_09d072f0);
    CTelCallInformation call;
    trace.info(s_097060f0);
    call.m_id = id;
    trace.info(s_09706110, call.m_id);
    switch (state) {
    case AT_CALLSTATE_IDLE:
        call.m_state = CALLSTATE_IDLE;
        trace.info(s_09706124);
        break;
    case AT_CALLSTATE_INCOMING:
    case AT_CALLSTATE_WAITING:
        call.m_state = CALLSTATE_RINGING;
        trace.info(s_09706154);
        break;
    case AT_CALLSTATE_DIALLING:
        call.m_state = CALLSTATE_DIALLING;
        trace.info(s_09706188);
        break;
    case AT_CALLSTATE_ALERTING:
        call.m_state = CALLSTATE_ALERTING;
        trace.info(s_097061bc);
        break;
    case AT_CALLSTATE_ACTIVE:
        call.m_state = CALLSTATE_ACTIVE;
        trace.info(s_097061f0);
        break;
    case AT_CALLSTATE_HOLD:
        call.m_state = CALLSTATE_HOLD;
        trace.info(s_09706224);
        break;
    }
    if (mpty <= 0) {
        call.m_mpty = MPTY_SINGLE;
        trace.info(s_09706254);
    } else {
        call.m_mpty = MPTY_CONFERENCE;
        trace.info(s_09706280);
    }
    call.m_number = number;
    if (trace.isEnabled(64))
        trace.debug(s_097062b0, number.c_str());
    call.m_numberType = numberType == NTYPE_INT ? NTYPE_INT : NTYPE_NOINT;
    if (numberType == NTYPE_INT)
        trace.info(s_097062c8);
    else
        trace.info(s_097062fc);
    switch (callType) {
    case AT_CALLTYPE_VOICE:
        call.m_callType = CALLTYPE_VOICE;
        trace.info(s_09706330);
        break;
    case AT_CALLTYPE_EMERGENCY:
        call.m_callType = CALLTYPE_EMERGENCY;
        trace.info(s_09706360);
        break;
    default:
        trace.error(s_09706394);
        break;
    }
    if (emptyCallString == name) {
        call.m_remName = s_097063b4;
        call.m_nameTempInvalid = 1;
        trace.info(s_097063b8);
    } else {
        call.m_remName = name;
        call.m_nameTempInvalid = 0;
        trace.info(s_09706408);
    }
    trace.info(s_09706454, call.m_remName.c_str());
    return call;
}
