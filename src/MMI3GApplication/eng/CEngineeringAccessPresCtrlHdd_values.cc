/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN15CHddTemperatureC1ERKS_=0x085393dc _ZN15CHddTemperatureD1Ev=0x085393f0 _ZN15CHddDiagnosticsC1ERKS_=0x0853968c _ZN15CHddDiagnosticsD1Ev=0x08539728 _ZN9CHBStringC1Ej=0x08079034 */
#define CHBSTRING_IMPL
#include "CEngineeringAccessPresCtrlHdd.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d046f4");
extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d046e8");
extern const CHBTraceInfo traceRequestReadString __asm__("d_09d046c4");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096d7f80");
extern const char sSetMedia[] __asm__("s_096d7fc4");
extern const char sRequestWriteIntValueForStoringMediaIsToo[] __asm__("s_096d7fd4");
extern const char sMkqnx6fsQDevHd0t77[] __asm__("s_096d8034");
extern const char sHddFormatFromDiagnoseMntNavDev[] __asm__("s_096d804c");
extern const char sMkqnx6fsQDevHd0t78[] __asm__("s_096d808c");
extern const char sHddFormatFromDiagnoseMntMediadiskDev[] __asm__("s_096d80a4");
extern const char sMkqnx6fsQDevHd0t79[] __asm__("s_096d80e8");
extern const char sHddFormatFromDiagnoseMntSdsDev[] __asm__("s_096d8100");
extern const char sMkqnx6fsQDevHd0t187[] __asm__("s_096d8140");
extern const char sHddFormatFromDiagnoseMntGracenoteDev[] __asm__("s_096d815c");
extern const char sMkqnx6fsQDevHd0t1871[] __asm__("s_096d81a4");
extern const char sHddFormatFromDiagnoseMntMmebackup1Dev[] __asm__("s_096d81c0");
extern const char sMkqnx6fsQDevHd0t1872[] __asm__("s_096d8208");
extern const char sHddFormatFromDiagnoseMntPersistenceDev[] __asm__("s_096d8224");
extern const char sInvalidInputValue[] __asm__("s_096d8270");
extern const char sRequestWriteIntTheQnxResultCodeIndicatesAn[] __asm__("s_096d8288");
extern const char sTheQnxResultCode[] __asm__("s_096d82ec");
extern const char sHdd[] __asm__("s_096d8304");
extern const char sNotInTheSwitchKey[] __asm__("s_096d8308");
extern const char sRequestReadIntKey[] __asm__("s_096d8320");
extern const char sGetMedia[] __asm__("s_096d8358");
extern const char sHddCurrentTemperature[] __asm__("s_096d8368");
extern const char sTheCurrentTemperatureIsUnknown[] __asm__("s_096d8380");
extern const char sCurrentTemperatureGradient[] __asm__("s_096d83a4");
extern const char sRequestReadIntHddCurrentTemperatureGetParamConnectionsStatusListWasInvalid[] __asm__("s_096d83cc");
extern const char sHddMaxTemperature[] __asm__("s_096d8440");
extern const char sRequestReadIntHddMaxTemperatureGetDataOk[] __asm__("s_096d8454");
extern const char sMaxTemperatureIs[] __asm__("s_096d84a4");
extern const char sHighestTemperature[] __asm__("s_096d84bc");
extern const char sHighestTemperatureIsInTheAppropriateRange[] __asm__("s_096d84d4");
extern const char sRequestReadIntHddMaxTemperatureGetHddDiagnosticsWasInvalid[] __asm__("s_096d8508");
extern const char sHddDiagnosticDummyValue[] __asm__("s_096d856c");
extern const char sStateAtaAtapiCommandDummyValue[] __asm__("s_096d8588");
extern const char sSmartTestWasTartedAndErrorCode[] __asm__("s_096d85b0");
extern const char sSmartTestWasNeverStartedTherforeIs[] __asm__("s_096d85e8");
extern const char sHddIsAvailable[] __asm__("s_096d862c");
extern const char sHddIsNotAvailable[] __asm__("s_096d8640");
extern const char sRequestReadStringKey[] __asm__("s_096d8658");
extern const char sSdCard[] __asm__("s_096d8694");
extern const char sUsb[] __asm__("s_096d869c");
extern const char sUndefined[] __asm__("s_096d86a0");
extern const char sHddModel[] __asm__("s_096d86ac");
extern const char sHddFirmwareRevision[] __asm__("s_096d86b8");
extern const char sHddSerialNumber[] __asm__("s_096d86d0");
extern const char sInvalidKey[] __asm__("s_096d86e4");

extern "C" int system(const char *command) __asm__("FUN_085d08d4");
void logMessage(const char *module, int id, const char *text, int a, int b) __asm__("FUN_09027c40");

void CEngineeringAccessPresCtrlHdd::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    short result = 0;
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case 0xe0010:
        if (value == 1 || value == 2 || value == 3) {
            trace.info(sSetMedia, value);
            m_medium = value;
            m_listener->responseWriteInt(1, key, ENG_OK);
        } else {
            trace.error(sRequestWriteIntValueForStoringMediaIsToo, value);
            m_listener->responseWriteInt(1, key, 5);
        }
        break;
    case 0xe0061: {
        CHBString message(100u);
        switch (value) {
        case 1:
            result = system(sMkqnx6fsQDevHd0t77);
            message.format(sHddFormatFromDiagnoseMntNavDev, result);
            break;
        case 2:
            result = system(sMkqnx6fsQDevHd0t78);
            message.format(sHddFormatFromDiagnoseMntMediadiskDev, result);
            break;
        case 3:
            result = system(sMkqnx6fsQDevHd0t79);
            message.format(sHddFormatFromDiagnoseMntSdsDev, result);
            break;
        case 4:
            result = system(sMkqnx6fsQDevHd0t187);
            message.format(sHddFormatFromDiagnoseMntGracenoteDev, result);
            break;
        case 5:
            result = system(sMkqnx6fsQDevHd0t1871);
            message.format(sHddFormatFromDiagnoseMntMmebackup1Dev, result);
            break;
        case 6:
            result = system(sMkqnx6fsQDevHd0t1872);
            message.format(sHddFormatFromDiagnoseMntPersistenceDev, result);
            break;
        default:
            trace.info(sInvalidInputValue, value);
            result = -1;
            break;
        }
        if (result == -1) {
            trace.error(sRequestWriteIntTheQnxResultCodeIndicatesAn, -1);
            m_listener->responseWriteInt(1, key, ENG_TRANSACTION_FAILED);
        } else {
            trace.info(sTheQnxResultCode, result);
            m_listener->responseWriteInt(1, key, ENG_OK);
        }
        logMessage(sHdd, 69, message.c_str(), 0, 0);
        break;
    }
    default:
        trace.info(sNotInTheSwitchKey);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlHdd::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    int commandActive = 0;
    switch (key) {
    case 0xe0010:
        trace.info(sGetMedia, m_medium);
        m_listener->responseReadInt(1, key, m_medium, ENG_OK);
        break;
    case 0xe0043: {
        trace.info(sHddCurrentTemperature);
        CHddTemperature temperature(mHddMgrIntProxyPtr->getTemperature(m_60));
        if (m_60 == HDD_DATA_OK) {
            if (temperature.m_temperature <= -1000) {
                trace.info(sTheCurrentTemperatureIsUnknown);
                m_listener->responseReadInt(1, key, 0, ENG_OK);
            } else if (temperature.m_temperature >= 1500) {
                trace.info(sCurrentTemperatureGradient, temperature.m_temperature / 10, temperature.m_gradient);
                m_listener->responseReadInt(1, key, 250, ENG_OK);
            } else {
                trace.info(sCurrentTemperatureGradient, temperature.m_temperature / 10 + 100, temperature.m_gradient);
                m_listener->responseReadInt(1, key, temperature.m_temperature / 10 + 100, ENG_OK);
            }
        } else {
            trace.info(sRequestReadIntHddCurrentTemperatureGetParamConnectionsStatusListWasInvalid);
            m_listener->responseReadInt(1, key, 0, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    case 0xe0044: {
        trace.info(sHddMaxTemperature);
        CHddDiagnostics diagnostics(mHddMgrIntProxyPtr->getDiagnostics(m_60));
        if (m_60 == HDD_DATA_OK) {
            trace.info(sRequestReadIntHddMaxTemperatureGetDataOk);
            if (diagnostics.m_maxTemperature <= -1000) {
                trace.info(sMaxTemperatureIs, diagnostics.m_maxTemperature / 10);
                m_listener->responseReadInt(1, key, 0, ENG_OK);
            } else if (diagnostics.m_maxTemperature >= 1500) {
                trace.info(sHighestTemperature, diagnostics.m_maxTemperature / 10);
                m_listener->responseReadInt(1, key, 250, ENG_OK);
            } else {
                trace.info(sHighestTemperatureIsInTheAppropriateRange, diagnostics.m_maxTemperature / 10 + 100);
                m_listener->responseReadInt(1, key, diagnostics.m_maxTemperature / 10 + 100, ENG_OK);
            }
        } else {
            trace.info(sRequestReadIntHddMaxTemperatureGetHddDiagnosticsWasInvalid);
            m_listener->responseReadInt(1, key, 200, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    case 0xe0048:
        trace.info(sHddDiagnosticDummyValue);
        m_listener->responseReadInt(1, key, 0, ENG_TRANSACTION_FAILED);
        break;
    case 0xe004b: {
        int commandState = mHddMgrIntProxyPtr->getAtaCommandState(m_60);
        if (m_60 == HDD_DATA_OK) {
            if (commandState == 1) {
                commandActive = 1;
                m_listener->responseReadInt(1, key, commandActive, ENG_OK);
            } else {
                m_listener->responseReadInt(1, key, commandActive, ENG_OK);
            }
        } else {
            trace.info(sStateAtaAtapiCommandDummyValue);
            m_listener->responseReadInt(1, key, 0xaaaa, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    case 0xe004c:
        if (m_selfTestStarted == true) {
            trace.info(sSmartTestWasTartedAndErrorCode, m_deviceErrorCode);
            m_listener->responseReadInt(1, key, m_deviceErrorCode, ENG_OK);
        } else {
            trace.info(sSmartTestWasNeverStartedTherforeIs);
            m_listener->responseReadInt(1, key, m_deviceErrorCode, 5);
        }
        break;
    case 0xe0056:
        mHddMgrIntProxyPtr->requestSmartStatus(this);
        break;
    case 0xe0057:
        mHddMgrIntProxyPtr->requestDeviceDiagnostic(this, 7);
        m_selfTestRequests.m_bits.m_diagnostic = true;
        m_selfTestStarted = false;
        break;
    case 0xe0049:
        mHddMgrIntProxyPtr->requestDeviceDiagnostic(this, 0);
        m_selfTestRequests.m_bits.m_shortTest = true;
        break;
    case 0xe004a:
        mHddMgrIntProxyPtr->requestDeviceDiagnostic(this, 1);
        m_selfTestRequests.m_bits.m_extendedTest = true;
        break;
    case 0xe0060:
        mHddMgrIntProxyPtr->requestDeviceDiagnostic(this, 2);
        m_selfTestRequests.m_bits.m_abort = true;
        break;
    case 0xe0062: {
        int presence = mHddMgrIntProxyPtr->getPresence(m_60);
        bool available = m_60 == HDD_DATA_OK && presence == 0;
        if (available) {
            trace.info(sHddIsAvailable);
            m_listener->responseReadInt(1, key, 1, ENG_OK);
        } else {
            trace.info(sHddIsNotAvailable);
            m_listener->responseReadInt(1, key, 0, ENG_OK);
        }
        break;
    }
    default:
        trace.info(sNotInTheSwitchKey);
        m_listener->responseReadInt(1, key, 0, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlHdd::requestReadString(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadString);
    trace.info(sRequestReadStringKey, key);
    switch (key) {
    case 0xe0020:
        switch (m_medium) {
        case 1:
            m_listener->responseReadString(1, key, sSdCard, ENG_OK);
            break;
        case 2:
            m_listener->responseReadString(1, key, sHdd, ENG_OK);
            break;
        case 3:
            m_listener->responseReadString(1, key, sUsb, ENG_OK);
            break;
        default:
            m_listener->responseReadString(1, key, sUndefined, ENG_OK);
            break;
        }
        break;
    case 0xe0040:
        trace.info(sHddModel);
        m_identificationRequests |= 1 << HDD_REQUEST_MODEL;
        mHddMgrIntProxyPtr->requestHddIdentification(this);
        break;
    case 0xe0041:
        trace.info(sHddFirmwareRevision);
        m_identificationRequests |= 1 << HDD_REQUEST_FIRMWARE_REVISION;
        mHddMgrIntProxyPtr->requestHddIdentification(this);
        break;
    case 0xe0042:
        trace.info(sHddSerialNumber);
        m_identificationRequests |= 1 << HDD_REQUEST_SERIAL_NUMBER;
        mHddMgrIntProxyPtr->requestHddIdentification(this);
        break;
    default: {
        CHBString text(sInvalidKey);
        m_listener->responseReadString(1, key, text, ENG_INVALID_KEY);
        break;
    }
    }
}
