/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTelephonyActionHandlerImpl.h"

extern const CHBTraceInfo d_09d073e0 __asm__("d_09d073e0");
extern const CHBTraceInfo d_09d073d4 __asm__("d_09d073d4");
extern const CHBTraceInfo d_09d07380 __asm__("d_09d07380");
extern const char s_09708cd0[] __asm__("s_09708cd0");
extern const char s_09708d10[] __asm__("s_09708d10");
extern const char s_09708d50[] __asm__("s_09708d50");
extern const char s_09708d74[] __asm__("s_09708d74");
extern const char s_09708dc4[] __asm__("s_09708dc4");
extern const char s_097084f0[] __asm__("s_097084f0");
extern const char s_09708f00[] __asm__("s_09708f00");
extern const char s_09708f40[] __asm__("s_09708f40");

void CTelephonyActionHandlerImpl::sendResultSwitchPhonePower(const int &result, const int &status)
{
    CHBTrace trace(&d_09d073e0);
    switch (status) {
    case POWER_ON:
        m_phone->m_engineering.write(ENGINEERING_NAMESPACE, ENGINEERING_PHONE_POWER, 0, 1);
        break;
    case POWER_OFF:
        m_phone->m_engineering.write(ENGINEERING_NAMESPACE, ENGINEERING_PHONE_POWER, 0, 0);
        break;
    }
    if (result == 0)
        m_phone->responseSwitchPhonePower(0);
    else
        m_phone->responseSwitchPhonePower(1);
}

void CTelephonyActionHandlerImpl::switchPhonePower(const int &on)
{
    CHBTrace trace(&d_09d073d4);
    int validity = m_phone->m_nad.m_status->m_powerStatusValidity;
    int powerStatus = m_phone->m_nad.m_status->getPowerStatus();
    if (m_phone->getNadType() == NAD_ACTIVE) {
        if ((validity == VALIDITY_VALID && powerStatus != POWER_OFF && on == 0)
            || (validity == VALIDITY_VALID && powerStatus != POWER_ON && on == 1)) {
            m_phone->m_nad.switchPower(on);
            trace.info(s_09708cd0, powerStatus);
        } else {
            trace.info(s_09708d10, powerStatus);
            if (powerStatus == POWER_OFF) {
                trace.info(s_09708d50);
                m_phone->m_phoneFSM->switchState(EVENT_POWER_OFF);
            }
        }
    } else {
        int poweredOn = validity == VALIDITY_VALID && powerStatus != POWER_OFF;
        if (poweredOn) {
            trace.info(s_09708d74);
            m_phone->m_nad.switchPower(0);
        } else {
            trace.info(s_09708dc4);
        }
    }
}

void CTelephonyActionHandlerImpl::dialEmergencyCall()
{
    CHBTrace trace(&d_09d07380);
    CHBString number(m_phone->m_phoneFSM->m_emergencyNumber);
    if (number != s_097084f0) {
        trace.info(s_09708f00, number.c_str());
        m_phone->getCallListFSM()->dialEmergencyCall(number);
        m_phone->m_phoneFSM->setEmergencyNumber(s_097084f0);
    } else {
        trace.info(s_09708f40);
    }
}
