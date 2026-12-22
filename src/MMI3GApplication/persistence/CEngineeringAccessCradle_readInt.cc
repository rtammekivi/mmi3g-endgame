/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiCradleReadInt __asm__("d_09d0448c");
extern const char sReadInt[] __asm__("s_096d48d4");
extern const char sAntennaRequest[] __asm__("s_096d4910");
extern const char sAntennaOk[] __asm__("s_096d4930");
extern const char sNoCradle[] __asm__("s_096d4948");
extern const char sCradleRequest[] __asm__("s_096d4968");
extern const char sCradleOk[] __asm__("s_096d4988");
extern const char sCradleValid[] __asm__("s_096d49a0");
extern const char sCradleInvalid[] __asm__("s_096d49b8");
extern const char sPhoneRequest[] __asm__("s_096d49d0");
extern const char sPhoneOk[] __asm__("s_096d49f4");
extern const char sPhonePresent[] __asm__("s_096d4a14");
extern const char sPhoneMissing[] __asm__("s_096d4a24");
extern const char sButtonRequest[] __asm__("s_096d4a38");
extern const char sButtonOk[] __asm__("s_096d4a58");
extern const char sNotAvailable[] __asm__("s_096d4a74");
extern const char sAvailable[] __asm__("s_096d4ae4");
extern const char sInvalidKey[] __asm__("s_096d4b3c");
extern const char sReturnValue[] __asm__("s_096d4b88");

void CEngineeringAccessCradle::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiCradleReadInt);
    trace.info(sReadInt, key);
    unsigned value = 0;
    m_result = 4;
    switch (key) {
    case 0x150001: {
        trace.info(sAntennaRequest);
        m_value = m_client->m_cradleStatus;
        int cradle = m_client->cradleState();
        if (m_value == 2) {
            if (cradle == 1) {
                int status = m_client->m_antennaStatus;
                int state = m_client->antennaState();
                if (status == 2) {
                    trace.info(sAntennaOk);
                    switch (state) {
                    case 1:
                        value = 1;
                        break;
                    case 2:
                        value = 2;
                        break;
                    case 3:
                        value = 3;
                        break;
                    default:
                        value = 4;
                        break;
                    }
                    m_result = 0;
                }
            } else {
                value = 13;
                trace.info(sNoCradle);
            }
            m_result = 0;
        } else {
            value = 4;
        }
        break;
    }
    case 0x150002: {
        trace.info(sCradleRequest);
        m_value = m_client->m_cradleStatus;
        int state = m_client->cradleState();
        if (m_value == 2) {
            trace.info(sCradleOk);
            if (state == 1) {
                value = 0;
                trace.info(sCradleValid);
            } else {
                value = 1;
                trace.info(sCradleInvalid);
            }
            m_result = 0;
        }
        break;
    }
    case 0x150009: {
        trace.info(sPhoneRequest);
        m_value = m_client->m_phoneStatus;
        int state = m_client->phoneState();
        if (m_value == 2) {
            trace.info(sPhoneOk);
            if (state == 1) {
                value = 1;
                trace.info(sPhonePresent);
            } else {
                trace.info(sPhoneMissing);
            }
            m_result = 0;
        }
        break;
    }
    case 0x150000: {
        trace.info(sButtonRequest);
        m_value = m_client->m_buttonStatus;
        int state = m_client->buttonState();
        if (m_value == 2) {
            trace.info(sButtonOk);
            switch (state) {
            case 1:
                value = 1;
                break;
            case 2:
                value = 2;
                break;
            case 3:
                value = 4;
                break;
            default:
                value = 0;
                break;
            }
            m_result = 0;
        }
        break;
    }
    default:
        m_result = 2;
        break;
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key, value);
        break;
    case 0:
        trace.info(sAvailable, key, value);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    trace.info(sReturnValue, value);
    m_stub->responseReadInt(1, key, value, m_result);
}
