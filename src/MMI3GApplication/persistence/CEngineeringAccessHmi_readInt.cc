/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const long long engineeringMenuEvent __asm__("d_096cf750");
extern const CHBTraceInfo tiHmiReadInt __asm__("d_09d042a0");
extern const char sReadInt[] __asm__("s_096cf598");
extern const char sNotAccessible[] __asm__("s_096cf5d0");
extern const char sNotAvailable[] __asm__("s_096cf624");
extern const char sAvailable[] __asm__("s_096cf690");
extern const char sInvalidKey[] __asm__("s_096cf6e4");
extern const char sResponding[] __asm__("s_096cf72c");

void CEngineeringAccessHmi::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiHmiReadInt);
    trace.info(sReadInt, key);
    int value = -1;
    m_result = 4;
    switch (key) {
    case 0x1d0000: {
        m_value = m_state->popupLockStatus();
        int state = m_state->popupLock();
        if (m_value == 2) {
            value = state == 0;
            m_result = 0;
        }
        break;
    }
    case 0x1d0001: {
        m_value = m_state->menuTimeoutStatus();
        int state = m_state->menuTimeout();
        if (m_value == 2) {
            value = state;
            m_result = 0;
        }
        break;
    }
    case 0x1d0002:
        m_diagnosis->requestMenuTimeout(this);
        return;
    case 0x1d0003: {
        m_value = m_state->trafficProgramStatus();
        int state = m_state->trafficProgram();
        if (m_value == 2) {
            value = state;
            m_result = 0;
        }
        break;
    }
    case 0x1d0004:
        m_diagnosis->requestTrafficProgram(this);
        return;
    case 0x1d0005: {
        m_value = m_state->engineeringMenuStatus();
        int state = m_state->engineeringMenu();
        if (m_value == 2) {
            value = state;
            m_result = 0;
        } else {
            trace.warning(sNotAccessible);
            m_token = ((long long)(int)m_state << 32) + engineeringMenuEvent;
            m_request.m_key = key;
            m_request.m_type = 0;
            m_requests.append(m_token, m_request);
            m_state->attach(0xc0000004, this);
            return;
        }
        break;
    }
    case 0x1d0006:
        m_diagnosis->requestEngineeringMenu(this);
        return;
    case 0x1d0007: {
        m_value = m_state->languagePopupStatus();
        int state = m_state->languagePopup();
        if (m_value == 2) {
            value = state;
            m_result = 0;
        }
        break;
    }
    case 0x1d0008:
        m_diagnosis->requestLanguagePopup(this);
        return;
    case 0x1d000b: {
        m_value = m_state->languagesStatus();
        int state = m_state->languages();
        if (m_value == 2) {
            value = state;
            m_result = 0;
        }
        break;
    }
    case 0x1d000d:
        m_diagnosis->requestLanguageSynchronisation(this);
        return;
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
    trace.info(sResponding);
    m_stub->responseReadInt(1, key, value, m_result);
}
