/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CTelPhoneIdentityC1ERKS_=0x087369f0 _ZN17CTelPhoneIdentityD1Ev=0x08736a18 _ZN14CTelLockStatusC1Ev=0x087367f4 _ZN14CTelLockStatusD1Ev=0x0873683c */

#include "CTelephonyActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07464 __asm__("d_09d07464");
extern const CHBTraceInfo d_09d07440 __asm__("d_09d07440");
extern const CHBTraceInfo d_09d07434 __asm__("d_09d07434");
extern const CHBTraceInfo d_09d07428 __asm__("d_09d07428");
extern const CHBTraceInfo d_09d073f8 __asm__("d_09d073f8");
extern const CHBTraceInfo d_09d073c8 __asm__("d_09d073c8");
extern const char s_09708904[] __asm__("s_09708904");
extern const char s_09708940[] __asm__("s_09708940");
extern const char s_09708968[] __asm__("s_09708968");
extern const char s_09708994[] __asm__("s_09708994");
extern const char s_097089c4[] __asm__("s_097089c4");
extern const char s_097089f4[] __asm__("s_097089f4");
extern const char s_09708a28[] __asm__("s_09708a28");
extern const char s_09708a68[] __asm__("s_09708a68");
extern const char s_09708a90[] __asm__("s_09708a90");
extern const char s_09708ad0[] __asm__("s_09708ad0");
extern const char s_09708b10[] __asm__("s_09708b10");
extern const char s_09708b50[] __asm__("s_09708b50");
extern const char s_09708b94[] __asm__("s_09708b94");
extern const char s_09708be0[] __asm__("s_09708be0");
extern const char s_09708c2c[] __asm__("s_09708c2c");
extern const char s_09708c6c[] __asm__("s_09708c6c");
extern const char s_09708e14[] __asm__("s_09708e14");
extern const char s_09708e88[] __asm__("s_09708e88");

void CTelephonyActionHandlerImpl::request_codeRetryCounter()
{
    CHBTrace trace(&d_09d07464);
    int lockState = m_phone->m_phoneFSM->getLockState();
    int needsCode = (lockState >= 3 && lockState <= 5) || lockState == 7;
    if (!needsCode)
        needsCode = lockState == 13;
    if (needsCode) {
        m_phone->m_atHandler->requestRetryCounter();
    } else {
        m_phone->m_phoneFSM->m_retryCounter = 63;
        m_phone->m_phoneFSM->switchState(EVENT_CODE_REQUIRED);
    }
}

void CTelephonyActionHandlerImpl::enterPINAutomatically()
{
    CHBTrace trace(&d_09d07440);
    const CTelEnteredPin &pin = m_phone->m_phoneFSM->m_pin;
    CTelPhoneIdentity identity(m_phone->m_identity);
    trace.info(s_09708904);
    if (trace.isEnabled(64))
        trace.debug(s_09708940, pin.m_imsi.c_str(), identity.m_imsi.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_09708968, pin.m_simId.c_str(), identity.m_simId.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_09708994, pin.m_imei.c_str(), identity.m_imei.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_097089c4, pin.m_meImei.c_str(), identity.m_meImei.c_str());
    if (trace.isEnabled(64))
        trace.debug(s_097089f4, pin.m_bdAddr.c_str(), identity.m_bdAddr.c_str());
    switch (pin.m_type) {
    case TLC_UNDEF:
        trace.info(s_09708a28);
        break;
    case TLC_PIN:
        trace.info(s_09708a68);
        break;
    case TLC_PIN2:
        trace.info(s_09708a90);
        break;
    case TLC_PUK:
        trace.info(s_09708ad0);
        break;
    case TLC_PUK2:
        trace.info(s_09708b10);
        break;
    case TLC_LOCKCODE:
        trace.info(s_09708b50);
        break;
    case TLC_KEYPAD_LOCKCODE:
        trace.info(s_09708b94);
        break;
    case TLC_BARRING_PASSWORD:
        trace.info(s_09708be0);
        break;
    case TLC_SIM:
        trace.info(s_09708c2c);
        break;
    }
    if (pin.m_imsi == identity.m_imsi && pin.m_simId == identity.m_simId && pin.m_imei == identity.m_imei
        && pin.m_meImei == identity.m_meImei && pin.m_bdAddr == identity.m_bdAddr
        && pin.isUserCode())
        m_phone->m_device->enterCode(pin.m_type, pin);
    else
        m_phone->m_phoneFSM->switchState(EVENT_CODE_REQUIRED);
}

void CTelephonyActionHandlerImpl::setNADResetToTrue()
{
    CHBTrace trace(&d_09d07434);
    m_phone->m_phoneFSM->m_nadReset = 1;
}

void CTelephonyActionHandlerImpl::prepareHWInformation()
{
    CHBTrace trace(&d_09d07428);
    m_phone->m_atHandler->prepareHWInformation();
    m_phone->updateHandsFreeStatus(0);
}

void CTelephonyActionHandlerImpl::setLockState()
{
    CHBTrace trace(&d_09d073f8);
    CTelLockStatus status;
    switch (m_phone->m_phoneFSM->m_lockState) {
    case 0:
        status.m_state = 0;
        break;
    case 1:
        status.m_state = 1;
        break;
    case 2:
        status.m_state = 2;
        if (m_phone->getDeviceInfo().m_type == 0 || m_phone->getDeviceInfo().m_type == 2
            || m_phone->getDeviceInfo().m_type == 1)
            m_phone->m_phonebookDownload.start();
        break;
    case 3:
        status.m_state = 3;
        break;
    case 4:
        status.m_state = 4;
        break;
    case 5:
        status.m_state = 5;
        break;
    case 7:
        status.m_state = 6;
        break;
    case 9:
        status.m_state = 7;
        break;
    case 10:
        status.m_state = 8;
        break;
    case 13:
        status.m_state = 9;
        break;
    case 14:
        status.m_state = 10;
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(s_09708c6c, m_phone->m_phoneFSM->m_lockState);
        status.m_state = 0;
        break;
    }
    status.m_retryCounter = m_phone->m_phoneFSM->m_retryCounter;
    m_phone->updateLockState(status);
}

void CTelephonyActionHandlerImpl::notifyExternalLockStateTimeout()
{
    CHBTrace trace(&d_09d073c8);
    if (m_phone->getDeviceInfo().m_state == ACTIVATIONSTATE_PHONE_ON) {
        trace.error(s_09708e14, m_phone->m_phoneFSM->getReportedDevice());
        m_phone->m_bluetoothProxy->requestLockState(m_phone->m_phoneFSM->getReportedDevice(), 0);
    } else {
        trace.info(s_09708e88);
    }
}
