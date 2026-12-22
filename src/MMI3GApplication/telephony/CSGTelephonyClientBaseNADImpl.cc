/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CSGTelephonyClientBaseImpl.h"

extern const CHBTraceInfo d_09d07020 __asm__("d_09d07020");
extern const char s_0970391c[] __asm__("s_0970391c");
extern const char s_09703958[] __asm__("s_09703958");
extern const char s_097039b0[] __asm__("s_097039b0");
extern const CHBTraceInfo d_09d07008 __asm__("d_09d07008");
extern const char s_097039f8[] __asm__("s_097039f8");
extern const CHBTraceInfo d_09d07014 __asm__("d_09d07014");
extern const char s_09703a1c[] __asm__("s_09703a1c");
extern const unsigned char nadInstanceId __asm__("d_096f886e");

void CSGTelephonyClientBaseNADImpl::onPowerStatusUpdate(const int &status, const int &validity)
{
    CHBTrace trace(&d_09d07020);
    trace.info(s_0970391c, status, m_nadSwitchOnAllowed);
    if (m_nadSwitchOnAllowed && validity == 2) {
        if (m_phone->m_phoneFSM)
            m_phone->m_phoneFSM->m_powerStatus = status;
        switch (status) {
        case POWER_ON:
            m_phone->m_phoneFSM->onPowerOn();
            break;
        case POWER_OFF:
            m_phone->m_phoneFSM->onPowerOff();
            m_phone->m_driverStub.notify(0xc0000004);
            break;
        case POWER_ON_PENDING:
            m_phone->m_phoneFSM->onPowerOnPending();
            break;
        case POWER_OFF_PENDING:
            m_phone->m_phoneFSM->onPowerOffPending();
            break;
        }
    } else {
        if (m_phone->m_phoneFSM)
            m_phone->m_phoneFSM->setPowerStatus(0);
        if (status == POWER_ON) {
            requestSwitchPhonePower(0);
            trace.info(s_09703958);
        } else {
            trace.info(s_097039b0, status);
        }
    }
}

void CSGTelephonyClientBaseNADImpl::onIMEIUpdate(const CHBString &imei, const int &validity)
{
    CHBTrace trace(&d_09d07008);
    if (trace.isEnabled(64))
        trace.debug(s_097039f8, imei.c_str());
    int state = validity;
    if (state == 2 && imei != emptyTelString) {
        if (m_phone->getIdentity().m_imei == emptyTelString) {
            m_phone->getIdentity().m_imei = imei;
            m_phone->getIdentity().m_imeiValidity = state;
            m_phone->notify(0xc000000c);
        }
        m_phone->m_phoneFSM->m_nadImei = imei;
        m_phone->getPhoneFSM()->onIdentityUpdate();
    }
}

void CSGTelephonyClientBaseNADImpl::onAvailableInstIDsUpdate(const CTelInstanceIdList &ids)
{
    CHBTrace trace(&d_09d07014);
    for (int i = 0; i < ids.count(); i++) {
        int id = ids[i];
        if (id == nadInstanceId) {
            trace.info(s_09703a1c, id);
            connect(id);
            m_phone->m_phoneFSM->onDeviceConnected();
        }
    }
}
