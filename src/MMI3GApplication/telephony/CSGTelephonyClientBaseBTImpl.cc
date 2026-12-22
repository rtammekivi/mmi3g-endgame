/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CTelDeviceInfoC1ERKS_=0x087366f8 _ZN14CTelDeviceInfoD1Ev=0x08736718 */

#include "CSGTelephonyClientBaseImpl.h"

extern const CHBTraceInfo d_09d07074 __asm__("d_09d07074");
extern const char s_09703e84[] __asm__("s_09703e84");
extern const CHBTraceInfo d_09d0705c __asm__("d_09d0705c");
extern const char s_09703ea8[] __asm__("s_09703ea8");
extern const char s_09703edc[] __asm__("s_09703edc");
extern const CHBTraceInfo d_09d07068 __asm__("d_09d07068");
extern const char s_09703f14[] __asm__("s_09703f14");
extern const char s_09703f54[] __asm__("s_09703f54");
extern const unsigned char btInstanceId __asm__("d_096f886d");

void CSGTelephonyClientBaseBTImpl::onIMEIUpdate(const CHBString &imei, const int &validity)
{
    CHBTrace trace(&d_09d07074);
    if (trace.isEnabled(64))
        trace.debug(s_09703e84, imei.c_str());
    if (validity == 2)
        m_phone->m_phoneFSM->m_meImei = imei;
    else
        m_phone->m_phoneFSM->m_meImei = emptyTelString;
    m_phone->m_phoneFSM->onIdentityUpdate();
}

void CSGTelephonyClientBaseBTImpl::onDeviceSupportsInBandRingingUpdate(const int &supported, const int &validity)
{
    CHBTrace trace(&d_09d0705c);
    CTelDeviceInfo info = m_phone->getDeviceInfo();
    if (validity == 2 && supported) {
        info.m_features |= FEATURE_INBAND;
        trace.info(s_09703ea8);
    } else {
        info.m_features &= ~FEATURE_INBAND;
        trace.info(s_09703edc);
    }
    m_phone->updateDeviceInfo(info);
}

void CSGTelephonyClientBaseBTImpl::onAvailableInstIDsUpdate(const CTelInstanceIdList &ids)
{
    CHBTrace trace(&d_09d07068);
    if (ids.count() <= 1) {
        trace.warning(s_09703f14);
        return;
    }
    for (int i = 0; i < ids.count(); i++) {
        int id = ids[i];
        if (id == btInstanceId) {
            trace.info(s_09703f54, id);
            connect(id);
        }
    }
}
