/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTelephonyActionHandlerImpl.h"

extern void logTelHfpConnected(const char *address, const char *imei, const char *a, const char *b, const char *c,
    const char *d, int e, int f) __asm__("FUN_09027e34");
extern const CHBTraceInfo d_09d0756c __asm__("d_09d0756c");
extern const CHBTraceInfo d_09d07524 __asm__("d_09d07524");
extern const CHBTraceInfo d_09d07500 __asm__("d_09d07500");
extern const CHBTraceInfo d_09d074f4 __asm__("d_09d074f4");
extern const CHBTraceInfo d_09d074e8 __asm__("d_09d074e8");
extern const CHBTraceInfo d_09d074ac __asm__("d_09d074ac");
extern const CHBTraceInfo d_09d074a0 __asm__("d_09d074a0");
extern const CHBTraceInfo d_09d07560 __asm__("d_09d07560");
extern const char s_097084f0[] __asm__("s_097084f0");
extern const char s_09708498[] __asm__("s_09708498");
extern const char s_097084c0[] __asm__("s_097084c0");

void CTelephonyActionHandlerImpl::reset_FSM()
{
    CHBTrace trace(&d_09d0756c);
    m_phone->notifyReset(0xc0000009);
    m_phone->m_phoneFSM->m_reset = 1;
}

void CTelephonyActionHandlerImpl::set_AS_INIT()
{
    CHBTrace trace(&d_09d07524);
    m_phone->m_phoneFSM->setConnectionActive(0);
    m_phone->m_callActivity.set(0);
    m_phone->setActivationState(ACTIVATIONSTATE_INIT);
    m_phone->resetData();
}

void CTelephonyActionHandlerImpl::set_AS_PHONE_ON()
{
    CHBTrace trace(&d_09d07500);
    m_phone->m_callActivity.set(1);
    m_phone->setActivationState(ACTIVATIONSTATE_PHONE_ON);
    if (m_phone->getDeviceInfo().m_type == DEVICE_HFP) {
        logTelHfpConnected(m_phone->getIdentity().m_bdAddr.c_str(), m_phone->getIdentity().m_meImei.c_str(), s_097084f0, s_097084f0,
            s_097084f0, s_097084f0, 0, 0);
    } else if (m_phone->getNetworkType() == 2) {
        m_phone->m_atHandler->requestStatus();
    }
}

void CTelephonyActionHandlerImpl::set_AS_POWER_OFF()
{
    CHBTrace trace(&d_09d074f4);
    m_phone->m_phoneFSM->m_connectionActive = 1;
    m_phone->m_callActivity.set(0);
    m_phone->setActivationState(ACTIVATIONSTATE_POWER_OFF);
    if (m_phone->m_phoneFSM->m_emergencyNumber != s_097084f0) {
        m_phone->setActivationState(ACTIVATIONSTATE_EMERGENCY_CALL);
        m_phone->m_nad.switchPower(1);
    }
}

void CTelephonyActionHandlerImpl::set_AS_POWER_OFF_HIGHTEMP()
{
    CHBTrace trace(&d_09d074e8);
    m_phone->m_phoneFSM->m_connectionActive = 1;
    m_phone->m_callActivity.set(0);
    m_phone->setActivationState(ACTIVATIONSTATE_POWER_OFF_HIGHTEMP);
}

void CTelephonyActionHandlerImpl::register_ActiveConnection()
{
    CHBTrace trace(&d_09d074ac);
    m_phone->m_phoneFSM->m_connectionActive = 1;
    m_phone->m_callActivity.setConnected(1);
    m_phone->m_connectionNotifier.notify(0xc0000008, 1);
    m_phone->m_bluetoothProxy->registerListener(0xc0000000, m_phone->m_bluetoothListener);
}

void CTelephonyActionHandlerImpl::deregister_ActiveConnection()
{
    CHBTrace trace(&d_09d074a0);
    m_phone->m_phoneFSM->setConnectionActive(0);
    m_phone->m_callActivity.setConnected(0);
    m_phone->m_connectionNotifier.notify(0xc0000008, 0);
    m_phone->m_bluetoothProxy->deregisterListener(0xc0000000, m_phone->m_bluetoothListener);
}

void CTelephonyActionHandlerImpl::connect_device()
{
    CHBTrace trace(&d_09d07560);
    int type = m_phone->getDeviceInfo().m_type;
    switch (type) {
    case 0:
    case 1:
    case 2:
    case 4:
        trace.info(s_09708498);
        m_phone->connectNad();
        break;
    case DEVICE_HFP:
        trace.info(s_097084c0);
        m_phone->connectBluetooth();
        break;
    }
    if (type == 2 || type == DEVICE_HFP)
        m_phone->m_bluetoothProxy->registerListener(0xc0000001, m_phone->m_bluetoothListener);
}
