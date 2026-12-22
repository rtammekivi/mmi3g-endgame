/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */

#include "CSGTelephonyClientBaseImpl.h"

extern const CHBTraceInfo d_09d071e8 __asm__("d_09d071e8");
extern const char s_09704374[] __asm__("s_09704374");
extern const char s_09704390[] __asm__("s_09704390");
extern const char s_097043a4[] __asm__("s_097043a4");
extern const char s_097043c0[] __asm__("s_097043c0");
extern const char s_097043dc[] __asm__("s_097043dc");
extern const char s_09704400[] __asm__("s_09704400");
extern const char s_0970441c[] __asm__("s_0970441c");
extern const char s_09704438[] __asm__("s_09704438");
extern const char s_09704454[] __asm__("s_09704454");
extern const char s_0970446c[] __asm__("s_0970446c");
extern const char s_09704488[] __asm__("s_09704488");
extern const char s_097044a4[] __asm__("s_097044a4");
extern const char s_097044c8[] __asm__("s_097044c8");
extern const char s_097044f8[] __asm__("s_097044f8");
extern const char s_0970451c[] __asm__("s_0970451c");
extern const char s_09704534[] __asm__("s_09704534");
extern const char s_09704550[] __asm__("s_09704550");
extern const char s_0970456c[] __asm__("s_0970456c");
extern const char s_0970458c[] __asm__("s_0970458c");
extern const char s_09704594[] __asm__("s_09704594");
extern const CHBTraceInfo d_09d07158 __asm__("d_09d07158");
extern const char s_0970473c[] __asm__("s_0970473c");
extern const char s_09704784[] __asm__("s_09704784");
extern const char s_097047cc[] __asm__("s_097047cc");
extern const CHBTraceInfo d_09d0714c __asm__("d_09d0714c");
extern const char s_09704da8[] __asm__("s_09704da8");
extern const char s_09704e04[] __asm__("s_09704e04");
extern const CHBTraceInfo d_09d07140 __asm__("d_09d07140");
extern const CHBTraceInfo d_09d07104 __asm__("d_09d07104");

void CSGTelephonyClientBaseImpl::responseInvalid(unsigned id)
{
    CHBTrace trace(&d_09d071e8);
    CHBString name;
    switch (id) {
    case REQUEST_ACCEPT_CALL:
        name = s_09704374;
        break;
    case REQUEST_CLIR:
        name = s_09704390;
        break;
    case REQUEST_CALL_BARRING:
        name = s_097043a4;
        break;
    case REQUEST_CALL_FORWARD:
        name = s_097043c0;
        break;
    case REQUEST_CALL_WAITING_SERVICE:
        name = s_097043dc;
        break;
    case REQUEST_CHANGE_CODE:
        name = s_09704400;
        break;
    case REQUEST_DEFLECT_CALL:
        name = s_0970441c;
        break;
    case REQUEST_DIAL_NUMBER:
        name = s_09704438;
        break;
    case REQUEST_HANGUP:
        name = s_09704454;
        break;
    case REQUEST_JOIN_CALLS:
        name = s_0970446c;
        break;
    case REQUEST_PHONE_ENABLE:
        name = s_09704488;
        responsePhoneEnable(6);
        break;
    case REQUEST_PUT_ACTIVE_CALLS_ON_HOLD:
        name = s_097044a4;
        break;
    case REQUEST_RELEASE_ACTIVE_CALL_ACCEPT_HELD_CALL:
        name = s_097044c8;
        break;
    case REQUEST_RESUME_CALLS_ON_HOLD:
        name = s_097044f8;
        break;
    case REQUEST_SEND_DTMF:
        name = s_0970451c;
        break;
    case REQUEST_SPLIT_CALL:
        name = s_09704534;
        break;
    case REQUEST_SWAP_CALLS:
        name = s_09704550;
        break;
    case REQUEST_SWITCH_PHONE_POWER:
        name = s_0970456c;
        break;
    default:
        name.format(s_0970458c, id);
        break;
    }
    trace.error(s_09704594, name.c_str());
}

void CSGTelephonyClientBaseImpl::responseSwitchPhonePower(const int &result)
{
    CHBTrace trace(&d_09d07158);
    if (!result) {
        trace.info(s_0970473c);
    } else if (m_phone->m_phoneFSM->getPowerStatus() == POWER_ON_PENDING || m_phone->m_phoneFSM->getPowerStatus() == POWER_ON) {
        trace.info(s_09704784);
        m_phone->m_phoneFSM->onPowerOn();
    } else if (m_phone->m_phoneFSM->getPowerStatus() == POWER_OFF_PENDING || m_phone->m_phoneFSM->getPowerStatus() == POWER_OFF) {
        trace.info(s_097047cc);
        m_phone->m_phoneFSM->onPowerOff();
    }
}

void CSGTelephonyClientBaseImpl::responsePhoneEnable(const int &result)
{
    CHBTrace trace(&d_09d0714c);
    if (m_phone->m_phoneFSM->getLock().getState() == LOCK_ENABLE || m_phone->m_phoneFSM->m_lock.getState() == LOCK_DISABLE) {
        trace.info(s_09704da8);
    } else {
        trace.info(s_09704e04);
        m_phone->responsePhoneEnable(convertResult(result));
    }
}

void CSGTelephonyClientBaseImpl::responseChangeCode(const int &result)
{
    CHBTrace trace(&d_09d07140);
    switch (m_phone->m_phoneFSM->m_lock.m_state) {
    case LOCK_PIN:
        m_phone->responseChangeCode(0, convertResult(result));
        break;
    case LOCK_PUK:
        m_phone->responseChangeCode(1, convertResult(result));
        break;
    case LOCK_PIN2:
        m_phone->responseChangeCode(4, convertResult(result));
        break;
    case LOCK_ENABLE:
        m_phone->responsePhoneEnable(convertResult(result));
        break;
    case LOCK_DISABLE:
        m_phone->responsePhoneEnable(convertResult(result));
        break;
    }
}

void CSGTelephonyClientBaseImpl::requestChangeCodeFailed(int error)
{
    CHBTrace trace(&d_09d07104);
    switch (m_phone->m_phoneFSM->m_lock.m_state) {
    case LOCK_PIN:
        m_phone->responseChangeCode(0, convertError(error));
        break;
    case LOCK_PUK:
        m_phone->responseChangeCode(1, convertError(error));
        break;
    case LOCK_PIN2:
        m_phone->responseChangeCode(4, convertError(error));
        break;
    case LOCK_ENABLE:
        m_phone->responsePhoneEnable(convertError(error));
        break;
    case LOCK_DISABLE:
        m_phone->responsePhoneEnable(convertError(error));
        break;
    }
}
