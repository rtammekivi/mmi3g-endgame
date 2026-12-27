/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTelephonyActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07494 __asm__("d_09d07494");
extern const CHBTraceInfo d_09d07488 __asm__("d_09d07488");
extern const CHBTraceInfo d_09d07470 __asm__("d_09d07470");
extern const CHBTraceInfo d_09d07458 __asm__("d_09d07458");
extern const CHBTraceInfo d_09d0744c __asm__("d_09d0744c");
extern const CHBTraceInfo d_09d07374 __asm__("d_09d07374");
extern const char s_097084f4[] __asm__("s_097084f4");
extern const char s_09708528[] __asm__("s_09708528");
extern const char s_09708570[] __asm__("s_09708570");
extern const char s_097085c4[] __asm__("s_097085c4");
extern const char s_0970861c[] __asm__("s_0970861c");
extern const char s_09708660[] __asm__("s_09708660");
extern const char s_097086b0[] __asm__("s_097086b0");
extern const char s_097086f0[] __asm__("s_097086f0");
extern const char s_09708734[] __asm__("s_09708734");
extern const char s_0970879c[] __asm__("s_0970879c");
extern const char s_097087b8[] __asm__("s_097087b8");
extern const char s_097087ec[] __asm__("s_097087ec");
extern const char s_09708818[] __asm__("s_09708818");
extern const char s_0970884c[] __asm__("s_0970884c");
extern const char s_097088ac[] __asm__("s_097088ac");

void CTelephonyActionHandlerImpl::check_telDevice()
{
    CHBTrace trace(&d_09d07494);
    if (m_phone->m_phoneFSM->getReportedDevice() == 6 && m_phone->m_phoneFSM->getCurrentDevice() != 4) {
        m_phone->m_phoneFSM->switchState(EVENT_DEVICE_CHANGED);
    } else {
        int type = m_phone->getDeviceInfo().m_type;
        m_phone->m_phoneFSM->m_currentDevice = type;
        switch (type) {
        case 4:
            m_phone->m_phoneFSM->switchState(EVENT_NO_PHONE);
            break;
        case 0:
        case 1:
        case 2:
        case DEVICE_HFP:
            m_phone->m_phoneFSM->switchState(EVENT_DEVICE_CONNECTED);
            break;
        }
    }
}

void CTelephonyActionHandlerImpl::check_phoneSystemPowerStatus()
{
    CHBTrace trace(&d_09d07488);
    if (m_phone->getNadType() == NAD_ACTIVE)
        m_phone->m_engineering.read(ENGINEERING_NAMESPACE, ENGINEERING_PHONE_POWER, 0);
    else
        m_phone->m_phoneFSM->switchState(EVENT_NAD_DEACTIVATED);
}

void CTelephonyActionHandlerImpl::check_teldeviceActivationstate()
{
    CHBTrace trace(&d_09d07470);
    int attachState = m_phone->m_device->m_status->getAttachState();
    if (m_phone->getDeviceInfo().m_type == 4) {
        m_phone->m_phoneFSM->switchState(EVENT_NO_PHONE);
        trace.info(s_097084f4);
    } else {
        switch (attachState) {
        case AS_NO_PHONE_AVAILABLE:
            trace.info(s_09708528);
            break;
        case AS_PHONE_DETACHED:
            trace.info(s_09708570);
            break;
        case AS_PHONE_ATTACHED_POWER_STATUS_UNKNOWN:
            trace.info(s_097085c4);
            break;
        case AS_PHONE_POWER_OFF:
            trace.info(s_0970861c);
            break;
        case AS_POWER_ON_LOCK_STATUS_UNKNOWN:
            m_phone->m_phoneFSM->switchState(EVENT_PHONE_ATTACHED);
            trace.info(s_09708660);
            break;
        case AS_PHONE_LOCKED:
            m_phone->m_phoneFSM->switchState(EVENT_PHONE_ATTACHED);
            trace.info(s_097086b0);
            break;
        case AS_PHONE_NO_LOCK:
            m_phone->m_phoneFSM->switchState(EVENT_PHONE_ATTACHED);
            trace.info(s_097086f0);
            break;
        }
    }
}

void CTelephonyActionHandlerImpl::check_lockState()
{
    CHBTrace trace(&d_09d07458);
    int attachValidity;
    int attachState = m_phone->m_device->m_status->getAttachState(attachValidity);
    if ((attachValidity == VALIDITY_VALID) & (attachState == AS_PHONE_NO_LOCK)) {
        trace.info(s_09708734);
        m_phone->m_phoneFSM->m_lockState = 2;
        m_phone->m_phoneFSM->switchState(EVENT_LOCK_STATE_VALID);
    } else {
        int lockStateValidity;
        int lockState = m_phone->m_device->m_status->getLockState(lockStateValidity);
        if (lockStateValidity == VALIDITY_VALID) {
            m_phone->m_phoneFSM->m_lockState = lockState;
            trace.info(s_0970879c, lockState);
            switch (lockState) {
            case 2:
                if (m_phone->m_lockCodeMode == 0)
                    m_phone->m_atHandler->requestLockCode(1, 0);
                else if (m_phone->m_lockCodeMode == 1)
                    m_phone->m_atHandler->requestLockCode(1, 1);
                else
                    m_phone->m_atHandler->requestLockCode(1, 2);
            case 1:
            case 3:
            case 4:
            case 5:
            case 7:
            case 9:
            case 10:
            case 12:
            case 13:
            case 14:
                m_phone->m_phoneFSM->switchState(EVENT_LOCK_STATE_VALID);
                break;
            default:
                trace.info(s_097087b8);
                break;
            }
        } else {
            trace.info(s_097087ec);
            return;
        }
    }
}

void CTelephonyActionHandlerImpl::check_nadStatus()
{
    CHBTrace trace(&d_09d0744c);
    if (m_phone->getNadType() == NAD_NONE) {
        trace.info(s_09708818);
        return;
    }
    int validity = m_phone->m_nadStatus->m_hardwareStatusValidity;
    int hardwareStatus = m_phone->m_nadStatus->getHardwareStatus();
    if (validity == VALIDITY_VALID) {
        switch (hardwareStatus) {
        case 1:
        case 4:
        case 5:
        case 6:
            trace.info(s_0970884c, hardwareStatus);
            m_phone->m_phoneFSM->switchState(EVENT_NAD_NOT_FUNCTIONAL);
            break;
        }
    } else {
        trace.info(s_097088ac);
        m_phone->m_phoneFSM->switchState(EVENT_NAD_NOT_FUNCTIONAL);
    }
}

void CTelephonyActionHandlerImpl::check_currentPowerState()
{
    CHBTrace trace(&d_09d07374);
    int validity = m_phone->m_nad.getStatus()->m_powerStatusValidity;
    int powerStatus = m_phone->m_nad.getStatus()->getPowerStatus();
    if (validity != VALIDITY_VALID) {
        m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_UNKNOWN);
    } else {
        switch (powerStatus) {
        case POWER_UNKNOWN:
            m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_UNKNOWN);
            break;
        case POWER_SWITCHING:
            m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_SWITCHING);
            break;
        case POWER_ON:
            m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_ON);
            break;
        case POWER_OFF_HIGHTEMP:
            m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_HIGHTEMP);
            break;
        case POWER_OFF:
            m_phone->m_phoneFSM->switchState(EVENT_POWER_STATE_OFF);
            break;
        }
    }
}
