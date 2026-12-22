/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 __sdivsi3_i4=0x08048e3c */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04c00");
extern const char sRequestWriteIntNoNaviValue0x[] __asm__("s_096e34bc");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096e350c");
extern const char sDataForKeyTmcActualSetNot[] __asm__("s_096e3554");
extern const char sUnsupportedValue[] __asm__("s_096e35a0");
extern const char sDataForKeyTmcStoredNotAvailable[] __asm__("s_096e35bc");
extern const char sRemovedChecksDisabled[] __asm__("s_096e3604");
extern const char sErrorRemoving[] __asm__("s_096e3628");
extern const char sCreatedChecksEnabled[] __asm__("s_096e3640");
extern const char sErrorCreating[] __asm__("s_096e3660");
extern const char sNotInTheSwitch[] __asm__("s_096e3678");

extern const EngKey setTmcDisabledId __asm__("d_096e368c");
extern const char *checkFilePath __asm__("d_09a503f8");
extern CHBString persistencyCheckFile __asm__("d_09d04b84");
extern CHBString databaseCheckFile __asm__("d_09d04b80");

int naviCoding() __asm__("FUN_085ffa4c");
int removeFlagFile(const CHBString &name, const CHBString &path) __asm__("FUN_09078924");
int createFlagFile(const CHBString &name, const CHBString &path) __asm__("FUN_090787f4");

void CEngineeringAccessPresCtrlNavi::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    int coding = naviCoding();
    bool noNavi = coding == 0xff || coding == 1;
    if (noNavi || coding == 2) {
        trace.warning(sRequestWriteIntNoNaviValue0x, coding);
        m_listener->responseWriteInt(1, key, 6);
        return;
    }
    trace.info(sRequestWriteIntKeyValue, key, value);
    int status = ENG_OK;
    switch (key) {
    case 0x30060:
        mSPHMapEngineeringProxyPtr->requestSetFrameRate(1000 / value);
        break;
    case 0x30061:
        mSPHMapEngineeringProxyPtr->requestSetFrameTime(value * 10);
        break;
    case 0x30062:
        mSPHMapEngineeringProxyPtr->requestSetZoomLevel(value);
        break;
    case 0x30063:
        mSPHMapEngineeringProxyPtr->requestSetTileCount(value);
        break;
    case 0x30064:
        mSPHMapEngineeringProxyPtr->requestSetDetailLevel(value);
        break;
    case 0x30069:
        mSPHMapEngineeringProxyPtr->requestSetOverlay(value == 1);
        break;
    case 0x3006d:
        trace.info(sDataForKeyTmcActualSetNot);
        m_event = ((EngKey)(int)mSPHTmcEngineeringProxyPtr << 32) + setTmcDisabledId;
        m_request.key = key;
        m_request.type = ENG_WRITE_INT;
        m_pending.insert(m_event, m_request);
        mSPHTmcEngineeringProxyPtr->requestNotification(0x80000000, this);
        switch (value) {
        case 0:
            mSPHTmcEngineeringProxyPtr->requestSetTmcDisabled(0, 0);
            return;
        case 1:
            mSPHTmcEngineeringProxyPtr->requestSetTmcDisabled(1, 0);
            return;
        default:
            trace.info(sUnsupportedValue, value);
            status = ENG_TRANSACTION_FAILED;
            break;
        }
        break;
    case 0x3006e:
        trace.info(sDataForKeyTmcStoredNotAvailable);
        m_event = ((EngKey)(int)mSPHTmcEngineeringProxyPtr << 32) + setTmcDisabledId;
        m_request.key = key;
        m_request.type = ENG_WRITE_INT;
        m_pending.insert(m_event, m_request);
        mSPHTmcEngineeringProxyPtr->requestNotification(0x80000000, this);
        switch (value) {
        case 0:
            mSPHTmcEngineeringProxyPtr->requestSetTmcDisabled(0, 1);
            return;
        case 1:
            mSPHTmcEngineeringProxyPtr->requestSetTmcDisabled(1, 1);
            return;
        default:
            trace.info(sUnsupportedValue, value);
            status = ENG_TRANSACTION_FAILED;
            break;
        }
        break;
    case 0x30067:
        switch (value) {
        case 0:
            if (removeFlagFile(persistencyCheckFile, CHBString(checkFilePath)) == 1) {
                if (trace.isEnabled(64))
                    trace.debug(sRemovedChecksDisabled, checkFilePath, persistencyCheckFile.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sErrorRemoving, checkFilePath, persistencyCheckFile.c_str());
            }
            break;
        case 1:
            if (createFlagFile(persistencyCheckFile, CHBString(checkFilePath)) == 1) {
                if (trace.isEnabled(64))
                    trace.debug(sCreatedChecksEnabled, checkFilePath, persistencyCheckFile.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sErrorCreating, checkFilePath, persistencyCheckFile.c_str());
            }
            break;
        default:
            trace.info(sUnsupportedValue, value);
            status = ENG_TRANSACTION_FAILED;
            break;
        }
        break;
    case 0x30068:
        switch (value) {
        case 0:
            if (removeFlagFile(databaseCheckFile, CHBString(checkFilePath)) == 1) {
                if (trace.isEnabled(64))
                    trace.debug(sRemovedChecksDisabled, checkFilePath, databaseCheckFile.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sErrorRemoving, checkFilePath, databaseCheckFile.c_str());
            }
            break;
        case 1:
            if (createFlagFile(databaseCheckFile, CHBString(checkFilePath)) == 1) {
                if (trace.isEnabled(64))
                    trace.debug(sCreatedChecksEnabled, checkFilePath, databaseCheckFile.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sErrorCreating, checkFilePath, databaseCheckFile.c_str());
            }
            break;
        default:
            trace.info(sUnsupportedValue, value);
            status = ENG_TRANSACTION_FAILED;
            break;
        }
        break;
    default:
        trace.info(sNotInTheSwitch);
        status = ENG_INVALID_KEY;
        break;
    }
    m_listener->responseWriteInt(1, key, status);
}
