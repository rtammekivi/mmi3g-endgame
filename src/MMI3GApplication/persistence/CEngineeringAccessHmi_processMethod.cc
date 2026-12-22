/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiHmiProcessMethod __asm__("d_09d04288");
extern const char sResponseId[] __asm__("s_096ceb64");
extern const char sReturnType[] __asm__("s_096ceb74");
extern const char sErrorCode[] __asm__("s_096cebec");
extern const char sUnexpected[] __asm__("s_096cf54c");
extern const char sRequestError[] __asm__("s_096cf568");
extern const char sLanguages[] __asm__("s_096cf424");
extern const char sLanguagesCode[] __asm__("s_096cf480");
extern const char sLanguagesValid[] __asm__("s_096cf4a0");
extern const char sLanguagesInvalid[] __asm__("s_096cf4f8");
extern const char sStoreTraffic[] __asm__("s_096ceb84");
extern const char sStoreTrafficDone[] __asm__("s_096cec00");
extern const char sStoreTrafficFailed[] __asm__("s_096cec58");
extern const char sStorePopup[] __asm__("s_096cecb8");
extern const char sStorePopupDone[] __asm__("s_096ced20");
extern const char sStorePopupFailed[] __asm__("s_096ced78");
extern const char sStoreTimeout[] __asm__("s_096ceddc");
extern const char sStoreTimeoutDone[] __asm__("s_096cee3c");
extern const char sStoreTimeoutFailed[] __asm__("s_096cee8c");
extern const char sStoreMenu[] __asm__("s_096ceee4");
extern const char sStoreMenuDone[] __asm__("s_096cef4c");
extern const char sStoreMenuFailed[] __asm__("s_096cefa4");
extern const char sTraffic[] __asm__("s_096cf008");
extern const char sTrafficValid[] __asm__("s_096cf070");
extern const char sTrafficInvalid[] __asm__("s_096cf0c4");
extern const char sPopup[] __asm__("s_096cf114");
extern const char sPopupValid[] __asm__("s_096cf17c");
extern const char sPopupInvalid[] __asm__("s_096cf1d0");
extern const char sMenu[] __asm__("s_096cf220");
extern const char sMenuValid[] __asm__("s_096cf288");
extern const char sMenuInvalid[] __asm__("s_096cf2dc");
extern const char sTimeout[] __asm__("s_096cf32c");
extern const char sTimeoutValid[] __asm__("s_096cf38c");
extern const char sTimeoutInvalid[] __asm__("s_096cf3d8");

void CEngineeringAccessHmi::processMethod(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiHmiProcessMethod);
    unsigned code = event.m_code;
    trace.info(sResponseId, code);
    trace.info(sReturnType, event.m_type);
    int value = -1;
    switch (event.m_type) {
    case 0x200:
    case 0x201:
        switch (code) {
        case 0x80000006: {
            trace.info(sStoreTraffic);
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (m_value == 2) {
                trace.info(sErrorCode, error);
                trace.info(sStoreTrafficDone);
                m_stub->responseWriteInt(1, 0x1d0004LL, error);
            } else {
                trace.error(sStoreTrafficFailed);
                m_stub->responseWriteInt(1, 0x1d0004LL, 4);
            }
            break;
        }
        case 0x80000005: {
            trace.info(sStorePopup);
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (m_value == 2) {
                trace.info(sErrorCode, error);
                trace.info(sStorePopupDone);
                m_stub->responseWriteInt(1, 0x1d0008LL, error);
            } else {
                trace.error(sStorePopupFailed);
                m_stub->responseWriteInt(1, 0x1d0008LL, 4);
            }
            break;
        }
        case 0x80000007: {
            trace.info(sStoreTimeout);
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (m_value == 2) {
                trace.info(sErrorCode, error);
                trace.info(sStoreTimeoutDone);
                m_stub->responseWriteInt(1, 0x1d0002LL, error);
            } else {
                trace.error(sStoreTimeoutFailed);
                m_stub->responseWriteInt(1, 0x1d0002LL, 4);
            }
            break;
        }
        case 0x80000008: {
            trace.info(sStoreMenu);
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (m_value == 2) {
                trace.info(sErrorCode, error);
                trace.info(sStoreMenuDone);
                m_stub->responseWriteInt(1, 0x1d0006LL, error);
            } else {
                trace.error(sStoreMenuFailed);
                m_stub->responseWriteInt(1, 0x1d0006LL, 4);
            }
            break;
        }
        case 0x80000000: {
            trace.info(sTraffic);
            m_value = m_diagnosis->m_trafficProgramStatus;
            int state = m_diagnosis->trafficProgram();
            bool valid = false;
            if (m_value == 2)
                valid = true;
            else
                valid = false;
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (valid && m_value == 2) {
                trace.info(sErrorCode, error);
                int *target = &value;
                switch (state) {
                case 0:
                    value = 0;
                    break;
                case 1:
                    value = 1;
                    break;
                default:
                    *target = -1;
                    break;
                }
                trace.info(sTrafficValid, value);
                m_stub->responseReadInt(1, 0x1d0004LL, value, error);
            } else {
                trace.info(sTrafficInvalid);
                m_stub->responseReadInt(1, 0x1d0004LL, value, 4);
            }
            break;
        }
        case 0x80000001: {
            trace.info(sPopup);
            m_value = m_diagnosis->m_languagePopupStatus;
            int state = m_diagnosis->languagePopup();
            bool valid = false;
            if (m_value == 2)
                valid = true;
            else
                valid = false;
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (valid && m_value == 2) {
                trace.info(sErrorCode, error);
                convertLanguagePopup(state, value);
                trace.info(sPopupValid, value);
                m_stub->responseReadInt(1, 0x1d0008LL, value, error);
            } else {
                trace.info(sPopupInvalid);
                m_stub->responseReadInt(1, 0x1d0008LL, value, 4);
            }
            break;
        }
        case 0x80000004: {
            trace.info(sMenu);
            m_value = m_diagnosis->m_engineeringMenuStatus;
            int state = m_diagnosis->engineeringMenu();
            bool valid = false;
            if (m_value == 2)
                valid = true;
            else
                valid = false;
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (valid && m_value == 2) {
                trace.info(sErrorCode, error);
                value = state;
                trace.info(sMenuValid, value);
                m_stub->responseReadInt(1, 0x1d0006LL, value, error);
            } else {
                trace.info(sMenuInvalid);
                m_stub->responseReadInt(1, 0x1d0006LL, value, 4);
            }
            break;
        }
        case 0x80000003: {
            trace.info(sTimeout);
            m_value = m_diagnosis->m_menuTimeoutStatus;
            int state = m_diagnosis->menuTimeout();
            bool valid = false;
            if (m_value == 2)
                valid = true;
            else
                valid = false;
            m_value = m_diagnosis->m_storeStatus;
            signed char error = m_diagnosis->errorCode();
            if (valid && m_value == 2) {
                trace.info(sErrorCode, error);
                value = state;
                trace.info(sTimeoutValid, value);
                m_stub->responseReadInt(1, 0x1d0002LL, value, error);
            } else {
                trace.error(sTimeoutInvalid);
                m_stub->responseReadInt(1, 0x1d0002LL, value, 4);
            }
            break;
        }
        case 0x80000002: {
            trace.info(sLanguages);
            m_value = m_diagnosis->m_languageStatus;
            value = m_diagnosis->languageResult();
            bool valid = false;
            if (m_value == 2)
                valid = true;
            trace.info(sLanguagesCode, value);
            bool synchronised = false;
            if (valid && value == 1)
                synchronised = true;
            if (synchronised) {
                trace.info(sLanguagesValid, value);
                m_stub->responseReadInt(1, 0x1d000dLL, value, 0);
            } else {
                trace.info(sLanguagesInvalid);
                m_stub->responseReadInt(1, 0x1d000dLL, value, 4);
            }
            break;
        }
        default:
            trace.info(sUnexpected, code);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        trace.info(sRequestError, code);
        switch (code) {
        case 10:
            m_stub->responseWriteInt(1, 0x1d0004LL, 4);
            break;
        case 12:
            m_stub->responseWriteInt(1, 0x1d0008LL, 4);
            break;
        case 15:
            m_stub->responseWriteInt(1, 0x1d0002LL, 4);
            break;
        case 16:
            m_stub->responseWriteInt(1, 0x1d0006LL, 4);
            break;
        case 11:
            m_stub->responseReadInt(1, 0x1d0004LL, value, 4);
            break;
        case 13:
            m_stub->responseReadInt(1, 0x1d0008LL, value, 4);
            break;
        case 18:
            m_stub->responseReadInt(1, 0x1d0006LL, value, 4);
            break;
        case 17:
            m_stub->responseReadInt(1, 0x1d0002LL, value, 4);
            break;
        case 9:
            m_stub->responseReadInt(1, 0x1d000dLL, value, 4);
            break;
        }
        break;
    }
}
