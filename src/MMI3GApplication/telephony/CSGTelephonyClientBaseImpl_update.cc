/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */

#include "CSGTelephonyClientBaseImpl.h"

extern const CHBTraceInfo d_09d071ac __asm__("d_09d071ac");
extern const char s_0970462c[] __asm__("s_0970462c");
extern const CHBTraceInfo d_09d071a0 __asm__("d_09d071a0");
extern const char s_0970464c[] __asm__("s_0970464c");
extern const char s_09704670[] __asm__("s_09704670");
extern const CHBTraceInfo d_09d07188 __asm__("d_09d07188");
extern const CHBTraceInfo d_09d0717c __asm__("d_09d0717c");
extern const char s_09704710[] __asm__("s_09704710");
extern const CHBTraceInfo d_09d07170 __asm__("d_09d07170");
extern const char s_0970523c[] __asm__("s_0970523c");
extern const char s_09705258[] __asm__("s_09705258");
extern const char s_09705284[] __asm__("s_09705284");
extern const char s_097052e4[] __asm__("s_097052e4");
extern const char s_0970531c[] __asm__("s_0970531c");
extern const char s_0970537c[] __asm__("s_0970537c");
extern const char s_097053ac[] __asm__("s_097053ac");

void CSGTelephonyClientBaseImpl::onLockStatusUpdate(const int &status)
{
    CHBTrace trace(&d_09d071ac);
    trace.info(s_0970462c, status);
    if (status == 6)
        m_phone->m_device->requestCode(1, m_phone->m_phoneFSM->getPin().m_newCode, m_phone->m_phoneFSM->getPin().m_newCode);
    else if (status == 8)
        m_phone->m_device->requestCode(2, m_phone->m_phoneFSM->getPin().m_newCode, m_phone->m_phoneFSM->getPin().m_newCode);
    else
        m_phone->m_phoneFSM->onLockStatusUpdate();
    m_phone->updateLockStatus();
}

void CSGTelephonyClientBaseImpl::onHandsFreeStatusUpdate(const int &status, const int &validity)
{
    CHBTrace trace(&d_09d071a0);
    trace.info(s_0970464c, status);
    if (validity == 2) {
        if (m_phone->getDeviceInfo().m_type == DEVICE_HFP) {
            switch (status) {
            case 0:
                m_phone->updateHandsFreeStatus(0);
                break;
            case 1:
                m_phone->updateHandsFreeStatus(4);
                break;
            }
        } else {
            trace.info(s_09704670);
        }
    }
}

void CSGTelephonyClientBaseImpl::onIMSIUpdate(const CHBString &imsi, const int &validity)
{
    CHBTrace trace(&d_09d07188);
    if (validity == 2)
        m_phone->m_phoneFSM->m_imsi = imsi;
    else
        m_phone->m_phoneFSM->m_imsi = emptyTelString;
    m_phone->m_phoneFSM->onIdentityUpdate();
}

void CSGTelephonyClientBaseImpl::onSIMIDUpdate(const CHBString &simId, const int &validity)
{
    CHBTrace trace(&d_09d0717c);
    if (validity == 2) {
        m_phone->m_phoneFSM->m_simId = simId;
        m_phone->m_engineering.write(4, 0x30000, 0, simId + s_09704710);
    } else {
        m_phone->m_phoneFSM->m_simId = emptyTelString;
    }
    m_phone->m_phoneFSM->onIdentityUpdate();
}

void CSGTelephonyClientBaseImpl::onSignalQualityUpdate(const unsigned short &quality, const int &validity)
{
    CHBTrace trace(&d_09d07170);
    if (!m_phone->m_device) {
        trace.info(s_0970523c);
        return;
    }
    if (validity != 2) {
        if (m_phone->m_signalQualityAvailable) {
            m_phone->updateSignalQuality(0);
            trace.info(s_09705258);
        } else {
            trace.info(s_09705284);
        }
    } else if (quality == 99) {
        if (m_phone->m_signalQualityAvailable) {
            m_phone->updateSignalQuality(0);
            trace.info(s_097052e4);
        } else {
            trace.info(s_0970531c);
        }
    } else {
        m_phone->m_signalQualityAvailable = 1;
        if (m_phone->getRegistration() == 1 || m_phone->getRegistration() == 2) {
            m_phone->updateSignalQuality(quality);
            trace.info(s_0970537c, quality);
        } else {
            trace.info(s_097053ac);
        }
    }
}
