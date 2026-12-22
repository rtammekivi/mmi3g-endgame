/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 strcat=0x0804a8ec strcpy=0x08048cd0 _ZN18CHddIdentificationC1ERKS_=0x085398c8 _ZN18CHddIdentificationD1Ev=0x085398ec _ZN13CHBByteBufferC1ERKS_=0x085399f0 _ZN13CHBByteBufferD1Ev=0x085399a8 _ZThn116_N29CEngineeringAccessPresCtrlHdd12processEventERK27CHddMgrIntNotificationEvent=0x0893450c _ZN9CHBStringC1ERKS_=0x08078b38 fputs=0x0804ce38 */
#include "CEngineeringAccessPresCtrlHdd.h"

extern const CHBTraceInfo traceAppendSmartAttributes __asm__("d_09d0467c");
extern const CHBTraceInfo tracePrintSmartAttributes __asm__("d_09d046ac");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d046b8");
extern const char sSmartCapability[] __asm__("s_096d88cc");
extern const char sFormat[] __asm__("s_096d8768");
extern const char sOffLineDataCollectionCap[] __asm__("s_096d88f0");
extern const char sFormat2[] __asm__("s_096d88ec");
extern const char sOffLineDataCollectionStatus[] __asm__("s_096d8910");
extern const char sOffLineDataCollectionTime[] __asm__("s_096d8930");
extern const char sSelfTestExecutionStatus[] __asm__("s_096d8950");
extern const char sDeviceErrorLoggingCapability[] __asm__("s_096d8970");
extern const char sReadErrorRate[] __asm__("s_096d8990");
extern const char sFormat3[] __asm__("s_096d89b0");
extern const char sThroughPutPerformance[] __asm__("s_096d89b8");
extern const char sSpinUpTime[] __asm__("s_096d89d8");
extern const char sSpinUpCount[] __asm__("s_096d89f8");
extern const char sReallocatedSectorCount[] __asm__("s_096d8a18");
extern const char sSeekErrorRate[] __asm__("s_096d8a38");
extern const char sSeekTimePerformance[] __asm__("s_096d8a58");
extern const char sPowerOnHours[] __asm__("s_096d8a78");
extern const char sSpinRetryCount[] __asm__("s_096d8a98");
extern const char sPowerCycles[] __asm__("s_096d8ab8");
extern const char sPowerOffRetrctCount[] __asm__("s_096d8ad8");
extern const char sLoadCycleCount[] __asm__("s_096d8af8");
extern const char sCurrentTemperature[] __asm__("s_096d8b18");
extern const char sMaxTemperature[] __asm__("s_096d8b38");
extern const char sMinTemperature[] __asm__("s_096d8b58");
extern const char sCurrentReadingSectorCount[] __asm__("s_096d8b78");
extern const char sOfflineScanUncorSectorCount[] __asm__("s_096d8b98");
extern const char sCrcErrorCount[] __asm__("s_096d8bb8");
extern const char sDiskShift[] __asm__("s_096d8bd8");
extern const char sLoadedHours[] __asm__("s_096d8bf8");
extern const char sLoadRetryCount[] __asm__("s_096d8c18");
extern const char sLoadFriction[] __asm__("s_096d8c38");
extern const char sLoadInTime[] __asm__("s_096d8c58");
extern const char sWriteHead[] __asm__("s_096d8c78");
extern const char sText[] __asm__("s_096d8c98");
extern const char sNo[] __asm__("s_096d8c9c");
extern const char sProcessEventFromHddMgr[] __asm__("s_096d8cf0");
extern const char sDataOkFromTheHDDMgr[] __asm__("s_096d8d0c");
extern const char sUpdIdResponseHDDModel[] __asm__("s_096d8d24");
extern const char sSrvHDDMgrNotReadyYetRequestStateIs[] __asm__("s_096d8d44");
extern const char sInvalidKey[] __asm__("s_096d86e4");
extern const char sUpdIdResponseHDDFirmwareRevision[] __asm__("s_096d8d74");
extern const char sUpdIdResponseHDDSerialNumber[] __asm__("s_096d8d9c");
extern const char sDataNotOkFromResponseSMARTReadValues[] __asm__("s_096d8dc0");
extern const char sSomeErrorHasOccured[] __asm__("s_096d8dec");
extern const char sTheStatusX[] __asm__("s_096d8e08");
extern const char sTheOriginatorX[] __asm__("s_096d8e18");
extern const char sPrintingSmartToFile[] __asm__("s_096d8e2c");
extern const char sDataOkFromResponseSMARTReadTresholds[] __asm__("s_096d8e44");
extern const char sTheStatusIsNotValid[] __asm__("s_096d8e70");
extern const char sCouldNotGetDataOkFromResponseSMART[] __asm__("s_096d8e90");
extern const char sDataOkFromResponseSMARTReadLogSector[] __asm__("s_096d8ec8");
extern const char sCouldNotGetDataOkFromResponseSMART2[] __asm__("s_096d8ef4");
extern const char sRequestProcessingOk[] __asm__("s_096d8f2c");
extern const char sDiagSmartNormal[] __asm__("s_096d8f44");
extern const char sDiagSmartBad[] __asm__("s_096d8f58");
extern const char sRequestStatusDriveStatusEnum[] __asm__("s_096d8f68");
extern const char sCouldNotGetDataOkFromResponseSMART3[] __asm__("s_096d8f90");
extern const char sDiagnosticTestIsRunning[] __asm__("s_096d8fc4");
extern const char sTestForSmartExecuteDeviceDiagnosticWasOk[] __asm__("s_096d8fe0");
extern const char sTestForSmartExecuteDeviceDiagnosticWasNotOk[] __asm__("s_096d9010");
extern const char sStartDiagnosticTestFailed[] __asm__("s_096d9044");
extern const char sShortTestIsRunning[] __asm__("s_096d9068");
extern const char sStartShortDiagnosticTestFailed[] __asm__("s_096d9080");
extern const char sExtendedTestIsRunning[] __asm__("s_096d90ac");
extern const char sStartExtendedDiagnosticTestFailed[] __asm__("s_096d90c8");
extern const char sTestAborted[] __asm__("s_096d90f4");
extern const char sWasOk[] __asm__("s_096d9104");
extern const char sWasNotOk[] __asm__("s_096d910c");
extern const char sFailed[] __asm__("s_096d9118");
extern const char sUnknownResponse[] __asm__("s_096d9128");
extern const char sTheDeviceErrorCodeIs[] __asm__("s_096d913c");
extern const char sAnyOtheEvent[] __asm__("s_096d9158");

extern "C" char *strcpy(char *dst, const char *src) __asm__("FUN_08048cd0");
extern "C" char *strcat(char *dst, const char *src) __asm__("FUN_0804a8ec");
extern "C" int fclose(void *file) __asm__("FUN_0804b98c");
extern "C" int fputs(const char *text, void *file) __asm__("FUN_0804ce38");
void printSmartAttributes(const CHddSmartAttributes &attributes, void *file) __asm__("FUN_089338c8");

void CEngineeringAccessPresCtrlHdd::appendSmartAttributes(const CHddSmartAttributes &attributes, CHBList<char> &buffer)
{
    CHBTrace trace(&traceAppendSmartAttributes);
    CHBString number;
    hbBufferAppend(&buffer, sSmartCapability);
    number.format(sFormat, attributes.m_capability);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sOffLineDataCollectionCap);
    number.format(sFormat2, attributes.m_offlineCapability);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sOffLineDataCollectionStatus);
    number.format(sFormat2, attributes.m_offlineStatus);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sOffLineDataCollectionTime);
    number.format(sFormat, attributes.m_offlineTime);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSelfTestExecutionStatus);
    number.format(sFormat2, attributes.m_selfTestStatus);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sDeviceErrorLoggingCapability);
    hbBufferAppend(&buffer, attributes.m_errorLogging);
    hbBufferAppend(&buffer, sReadErrorRate);
    number.format(sFormat3, attributes.m_readErrorRate);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sThroughPutPerformance);
    number.format(sFormat3, attributes.m_throughput);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSpinUpTime);
    number.format(sFormat3, attributes.m_spinUpTime);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSpinUpCount);
    number.format(sFormat3, attributes.m_spinUpCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sReallocatedSectorCount);
    number.format(sFormat3, attributes.m_reallocatedSectorCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSeekErrorRate);
    number.format(sFormat3, attributes.m_seekErrorRate);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSeekTimePerformance);
    number.format(sFormat3, attributes.m_seekTimePerformance);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sPowerOnHours);
    number.format(sFormat3, attributes.m_powerOnHours);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sSpinRetryCount);
    number.format(sFormat3, attributes.m_spinRetryCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sPowerCycles);
    number.format(sFormat3, attributes.m_powerCycles);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sPowerOffRetrctCount);
    number.format(sFormat3, attributes.m_powerOffRetractCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sLoadCycleCount);
    number.format(sFormat3, attributes.m_loadCycleCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sCurrentTemperature);
    number.format(sFormat, attributes.m_temperature);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sMaxTemperature);
    number.format(sFormat, attributes.m_maxTemperature);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sMinTemperature);
    number.format(sFormat, attributes.m_minTemperature);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sReallocatedSectorCount);
    number.format(sFormat3, attributes.m_reallocationEventCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sCurrentReadingSectorCount);
    number.format(sFormat3, attributes.m_pendingSectorCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sOfflineScanUncorSectorCount);
    number.format(sFormat3, attributes.m_offlineUncorrectableCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sCrcErrorCount);
    number.format(sFormat3, attributes.m_crcErrorCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sDiskShift);
    number.format(sFormat3, attributes.m_diskShift);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sLoadedHours);
    number.format(sFormat3, attributes.m_loadedHours);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sLoadRetryCount);
    number.format(sFormat3, attributes.m_loadRetryCount);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sLoadFriction);
    number.format(sFormat3, attributes.m_loadFriction);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sLoadInTime);
    number.format(sFormat3, attributes.m_loadInTime);
    hbBufferAppend(&buffer, number);
    hbBufferAppend(&buffer, sWriteHead);
    number.format(sFormat3, attributes.m_writeHead);
    hbBufferAppend(&buffer, number);
    hbBufferTerminate(&buffer);
}

void printSmartAttributes(const CHddSmartAttributes &attributes, void *file)
{
    CHBTrace trace(&tracePrintSmartAttributes);
    char line[80];
    CHBString number;
    strcpy(line, sSmartCapability);
    number.format(sFormat, attributes.m_capability);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sOffLineDataCollectionCap);
    number.format(sFormat, attributes.m_offlineCapability);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sOffLineDataCollectionStatus);
    number.format(sFormat, attributes.m_offlineStatus);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sOffLineDataCollectionTime);
    number.format(sFormat, attributes.m_offlineTime);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSelfTestExecutionStatus);
    number.format(sFormat, attributes.m_selfTestStatus);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sDeviceErrorLoggingCapability);
    strcat(line, attributes.m_errorLogging.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sReadErrorRate);
    number.format(sFormat3, attributes.m_readErrorRate);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sThroughPutPerformance);
    number.format(sFormat3, attributes.m_throughput);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSpinUpTime);
    number.format(sFormat3, attributes.m_spinUpTime);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSpinUpCount);
    number.format(sFormat3, attributes.m_spinUpCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sReallocatedSectorCount);
    number.format(sFormat3, attributes.m_reallocatedSectorCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSeekErrorRate);
    number.format(sFormat3, attributes.m_seekErrorRate);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSeekTimePerformance);
    number.format(sFormat3, attributes.m_seekTimePerformance);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sPowerOnHours);
    number.format(sFormat3, attributes.m_powerOnHours);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sSpinRetryCount);
    number.format(sFormat3, attributes.m_spinRetryCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sPowerCycles);
    number.format(sFormat3, attributes.m_powerCycles);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sPowerOffRetrctCount);
    number.format(sFormat3, attributes.m_powerOffRetractCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sLoadCycleCount);
    number.format(sFormat3, attributes.m_loadCycleCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sCurrentTemperature);
    number.format(sFormat, attributes.m_temperature);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sMaxTemperature);
    number.format(sFormat, attributes.m_maxTemperature);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sMinTemperature);
    number.format(sFormat, attributes.m_minTemperature);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sReallocatedSectorCount);
    number.format(sFormat3, attributes.m_reallocationEventCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sCurrentReadingSectorCount);
    number.format(sFormat3, attributes.m_pendingSectorCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sOfflineScanUncorSectorCount);
    number.format(sFormat3, attributes.m_offlineUncorrectableCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sCrcErrorCount);
    number.format(sFormat3, attributes.m_crcErrorCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sDiskShift);
    number.format(sFormat3, attributes.m_diskShift);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sLoadedHours);
    number.format(sFormat3, attributes.m_loadedHours);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sLoadRetryCount);
    number.format(sFormat3, attributes.m_loadRetryCount);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sLoadFriction);
    number.format(sFormat3, attributes.m_loadFriction);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sLoadInTime);
    number.format(sFormat3, attributes.m_loadInTime);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
    strcpy(line, sWriteHead);
    number.format(sFormat3, attributes.m_writeHead);
    strcat(line, number.c_str());
    strcat(line, sText);
    fputs(line, file);
}

short CEngineeringAccessPresCtrlHdd::readShort(const char *data)
{
    if (!data)
        return 0;
    return (unsigned char)data[0] + ((unsigned)data[1] << 8);
}

long long CEngineeringAccessPresCtrlHdd::readRawValue(const char *data)
{
    if (!data)
        return 0;
    return (unsigned char)data[0] + ((long long)(unsigned char)data[1] << 8)
         + ((long long)(unsigned char)data[2] << 16)
         + ((long long)(unsigned char)data[3] << 24)
         + ((long long)(unsigned char)data[4] << 32)
         + ((long long)(unsigned char)data[5] << 40);
}

void CEngineeringAccessPresCtrlHdd::parseSmartData(const CHBByteBuffer &smartData)
{
    char data[512];
    smartData.copyTo(data, smartData.count());
    m_smartAttributes.m_offlineStatus = data[362];
    m_smartAttributes.m_selfTestStatus = data[363];
    m_smartAttributes.m_offlineTime = readShort(&data[364]);
    m_smartAttributes.m_offlineCapability = data[367];
    m_smartAttributes.m_capability = readShort(&data[368]);
    m_smartAttributes.m_errorLogging = sNo;
    for (unsigned short i = 2; i <= 361; i += 12) {
        switch ((unsigned char)data[i]) {
        case 1:
            m_smartAttributes.m_readErrorRate = readRawValue(&data[i + 5]);
            break;
        case 2:
            m_smartAttributes.m_throughput = readRawValue(&data[i + 5]);
            break;
        case 3:
            m_smartAttributes.m_spinUpTime = readRawValue(&data[i + 5]);
            break;
        case 4:
            m_smartAttributes.m_spinUpCount = readRawValue(&data[i + 5]);
            break;
        case 5:
            m_smartAttributes.m_reallocatedSectorCount = readRawValue(&data[i + 5]);
            break;
        case 7:
            m_smartAttributes.m_seekErrorRate = readRawValue(&data[i + 5]);
            break;
        case 8:
            m_smartAttributes.m_seekTimePerformance = readRawValue(&data[i + 5]);
            break;
        case 9:
            m_smartAttributes.m_powerOnHours = readRawValue(&data[i + 5]);
            break;
        case 10:
            m_smartAttributes.m_spinRetryCount = readRawValue(&data[i + 5]);
            break;
        case 12:
            m_smartAttributes.m_powerCycles = readRawValue(&data[i + 5]);
            break;
        case 192:
            m_smartAttributes.m_powerOffRetractCount = readRawValue(&data[i + 5]);
            break;
        case 193:
            m_smartAttributes.m_loadCycleCount = readRawValue(&data[i + 5]);
            break;
        case 194:
            m_smartAttributes.m_temperature = readShort(&data[i + 5]);
            m_smartAttributes.m_minTemperature = readShort(&data[i + 7]);
            m_smartAttributes.m_maxTemperature = readShort(&data[i + 9]);
            break;
        case 196:
            m_smartAttributes.m_reallocationEventCount = readRawValue(&data[i + 5]);
            break;
        case 197:
            m_smartAttributes.m_pendingSectorCount = readRawValue(&data[i + 5]);
            break;
        case 198:
            m_smartAttributes.m_offlineUncorrectableCount = readRawValue(&data[i + 5]);
            break;
        case 199:
            m_smartAttributes.m_crcErrorCount = readRawValue(&data[i + 5]);
            break;
        case 220:
            m_smartAttributes.m_diskShift = readRawValue(&data[i + 5]);
            break;
        case 222:
            m_smartAttributes.m_loadedHours = readRawValue(&data[i + 5]);
            break;
        case 223:
            m_smartAttributes.m_loadRetryCount = readRawValue(&data[i + 5]);
            break;
        case 224:
            m_smartAttributes.m_loadFriction = readRawValue(&data[i + 5]);
            break;
        case 226:
            m_smartAttributes.m_loadInTime = readRawValue(&data[i + 5]);
            break;
        case 240:
            m_smartAttributes.m_writeHead = readRawValue(&data[i + 5]);
            break;
        }
    }
}

void CEngineeringAccessPresCtrlHdd::processEvent(const CHddMgrIntNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(sProcessEventFromHddMgr);
    switch (event.id()) {
    case 0x80000004: {
        CHddIdentification identification(mHddMgrIntProxyPtr->getIdentification(m_60));
        int requestState;
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(requestState);
        if (isRequested(m_identificationRequests, HDD_REQUEST_MODEL)) {
            if (m_60 == HDD_DATA_OK && requestState == HDD_DATA_OK) {
                trace.info(sDataOkFromTheHDDMgr);
                if (status == 0) {
                    CHBString text = identification.m_model;
                    if (trace.isEnabled(64))
                        trace.debug(sUpdIdResponseHDDModel, text.c_str());
                    m_listener->responseReadString(1, 0xe0040, text, status);
                } else {
                    trace.info(sSrvHDDMgrNotReadyYetRequestStateIs, status);
                }
            } else {
                CHBString text(sInvalidKey);
                m_listener->responseReadString(1, 0xe0040, text, ENG_TRANSACTION_FAILED);
            }
        } else if (isRequested(m_identificationRequests, HDD_REQUEST_FIRMWARE_REVISION)) {
            if (m_60 == HDD_DATA_OK) {
                CHBString text = identification.m_firmwareRevision;
                if (trace.isEnabled(64))
                    trace.debug(sUpdIdResponseHDDFirmwareRevision, text.c_str());
                m_listener->responseReadString(1, 0xe0041, text, ENG_OK);
            } else {
                CHBString text(sInvalidKey);
                m_listener->responseReadString(1, 0xe0041, text, ENG_TRANSACTION_FAILED);
            }
        }
        if (isRequested(m_identificationRequests, HDD_REQUEST_SERIAL_NUMBER)) {
            if (m_60 == HDD_DATA_OK) {
                CHBString text = identification.m_serialNumber;
                if (trace.isEnabled(64))
                    trace.debug(sUpdIdResponseHDDSerialNumber, text.c_str());
                m_listener->responseReadString(1, 0xe0042, text, ENG_OK);
            } else {
                CHBString text(sInvalidKey);
                m_listener->responseReadString(1, 0xe0042, text, ENG_TRANSACTION_FAILED);
            }
        }
        m_identificationRequests = 0;
        break;
    }
    case 0x80000009: {
        int failed = 0;
        CHBList<char> buffer;
        CHBByteBuffer smartData(mHddMgrIntProxyPtr->getSmartValues(m_60));
        int requestState;
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(requestState);
        if (m_60 != HDD_DATA_OK || requestState != HDD_DATA_OK) {
            trace.info(sDataNotOkFromResponseSMARTReadValues);
            failed = 1;
        } else if (status || smartData.size() != 512) {
            trace.info(sSomeErrorHasOccured);
            failed = 1;
        }
        trace.info(sTheStatusX, status);
        trace.info(sTheOriginatorX, m_smartRequester);
        EngKey key;
        switch (m_smartRequester) {
        case SMART_REQUESTER_RAW:
            key = 0xe0053;
            if (failed) {
                m_listener->responseReadBuffer(1, key, buffer, 5);
            } else {
                for (unsigned i = 0; i < smartData.count(); ++i)
                    buffer.append(smartData.data()[i]);
                m_listener->responseReadBuffer(1, key, buffer, ENG_OK);
            }
            break;
        case SMART_REQUESTER_TEXT:
            key = 0xe0000;
            if (failed) {
                m_listener->responseReadBuffer(1, key, buffer, 5);
            } else {
                parseSmartData(smartData);
                appendSmartAttributes(m_smartAttributes, buffer);
                m_listener->responseReadBuffer(1, key, buffer, ENG_OK);
            }
            break;
        case SMART_REQUESTER_FILE:
            key = 0xe0030;
            if (failed) {
                m_listener->responseWriteString(1, key, ENG_TRANSACTION_FAILED);
            } else {
                trace.info(sPrintingSmartToFile);
                parseSmartData(smartData);
                printSmartAttributes(m_smartAttributes, m_file);
                fclose(m_file);
                m_listener->responseWriteString(1, key, ENG_OK);
            }
            break;
        }
        m_smartRequester = SMART_REQUESTER_NONE;
        break;
    }
    case 0x8000000a: {
        CHBList<char> buffer;
        CHBByteBuffer smartData(mHddMgrIntProxyPtr->getSmartThresholds(m_60));
        int requestState;
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(requestState);
        if (m_60 == HDD_DATA_OK && requestState == HDD_DATA_OK) {
            trace.info(sDataOkFromResponseSMARTReadTresholds);
            if (status == 0 && smartData.size() == 512) {
                trace.info(sTheStatusX, status);
                for (unsigned i = 0; i < smartData.count(); ++i)
                    buffer.append(smartData.data()[i]);
                m_listener->responseReadBuffer(1, 0xe0054, buffer, ENG_OK);
            } else {
                trace.info(sTheStatusIsNotValid);
                m_listener->responseReadBuffer(1, 0xe0054, buffer, 5);
            }
        } else {
            trace.info(sCouldNotGetDataOkFromResponseSMART);
            m_listener->responseReadBuffer(1, 0xe0054, buffer, 5);
        }
        break;
    }
    case 0x8000000b: {
        CHBList<char> buffer;
        CHBByteBuffer smartData(mHddMgrIntProxyPtr->getSmartLogSector(m_60));
        int requestState;
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(requestState);
        if (m_60 == HDD_DATA_OK && requestState == HDD_DATA_OK) {
            trace.info(sDataOkFromResponseSMARTReadLogSector);
            if (status == 0 && smartData.size() == 512) {
                trace.info(sTheStatusX, status);
                for (unsigned i = 0; i < smartData.count(); ++i)
                    buffer.append(smartData.data()[i]);
                m_listener->responseReadBuffer(1, 0xe0055, buffer, ENG_OK);
            } else {
                trace.info(sTheStatusIsNotValid);
                m_listener->responseReadBuffer(1, 0xe0055, buffer, 5);
            }
        } else {
            trace.info(sCouldNotGetDataOkFromResponseSMART2);
            m_listener->responseReadBuffer(1, 0xe0055, buffer, 5);
        }
        break;
    }
    case 0x8000000c: {
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(m_60);
        int smartState;
        int smartStatus = mHddMgrIntProxyPtr->getSmartStatus(smartState);
        if (m_60 == HDD_DATA_OK && smartState == HDD_DATA_OK) {
            if (status == 0) {
                trace.info(sRequestProcessingOk);
                if (smartStatus == 0) {
                    trace.info(sDiagSmartNormal);
                    m_listener->responseReadInt(1, 0xe0056, 1, ENG_OK);
                } else {
                    trace.info(sDiagSmartBad);
                    m_listener->responseReadInt(1, 0xe0056, 0, ENG_OK);
                }
            } else {
                trace.info(sRequestStatusDriveStatusEnum, status, smartStatus);
                m_listener->responseReadInt(1, 0xe0056, 0, 5);
            }
        } else {
            trace.info(sCouldNotGetDataOkFromResponseSMART3);
            m_listener->responseReadInt(1, 0xe0056, 0, 5);
        }
        break;
    }
    case 0x80000008: {
        unsigned status = mHddMgrIntProxyPtr->getRequestStatus(m_60);
        if (m_selfTestRequests.m_bits.m_diagnostic) {
            m_selfTestRequests.m_bits.m_diagnostic = false;
            if (m_60 == HDD_DATA_OK) {
                trace.info(sDiagnosticTestIsRunning);
                m_diagnosticStatus = status;
                if (status == 0) {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasOk);
                    m_listener->responseReadInt(1, 0xe0057, 1, ENG_OK);
                } else {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasNotOk);
                    m_listener->responseReadInt(1, 0xe0057, 0, ENG_OK);
                }
                m_selfTestStarted = true;
            } else {
                trace.info(sStartDiagnosticTestFailed);
                m_listener->responseReadInt(1, 0xe0057, 0, 5);
            }
        } else if (m_selfTestRequests.m_bits.m_shortTest) {
            m_selfTestRequests.m_bits.m_shortTest = false;
            if (m_60 == HDD_DATA_OK) {
                trace.info(sShortTestIsRunning);
                if (status == 0) {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasOk);
                    m_listener->responseReadInt(1, 0xe0049, 1, ENG_OK);
                } else {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasNotOk);
                    m_listener->responseReadInt(1, 0xe0049, 0, ENG_OK);
                }
            } else {
                trace.info(sStartShortDiagnosticTestFailed);
                m_listener->responseReadInt(1, 0xe0049, 0, 5);
            }
        } else if (m_selfTestRequests.m_bits.m_extendedTest) {
            m_selfTestRequests.m_bits.m_extendedTest = false;
            if (m_60 == HDD_DATA_OK) {
                trace.info(sExtendedTestIsRunning);
                if (status == 0) {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasOk);
                    m_listener->responseReadInt(1, 0xe004a, 1, ENG_OK);
                } else {
                    trace.info(sTestForSmartExecuteDeviceDiagnosticWasNotOk);
                    m_listener->responseReadInt(1, 0xe004a, 0, ENG_OK);
                }
            } else {
                trace.info(sStartExtendedDiagnosticTestFailed);
                m_listener->responseReadInt(1, 0xe004a, 0, 5);
            }
        } else if (m_selfTestRequests.m_bits.m_abort) {
            m_selfTestRequests.m_bits.m_abort = false;
            if (m_60 == HDD_DATA_OK) {
                trace.info(sTestAborted);
                if (status == 0) {
                    trace.info(sWasOk);
                    m_listener->responseReadInt(1, 0xe0060, 1, ENG_OK);
                } else {
                    trace.info(sWasNotOk);
                    m_listener->responseReadInt(1, 0xe0060, 0, ENG_OK);
                }
            } else {
                trace.info(sFailed);
                m_listener->responseReadInt(1, 0xe0060, 0, 5);
            }
        } else {
            trace.info(sUnknownResponse);
        }
        break;
    }
    case 0x8000000f: {
        int errorCode = mHddMgrIntProxyPtr->getDeviceErrorCode(m_60);
        if (m_60 == HDD_DATA_OK) {
            trace.info(sTheDeviceErrorCodeIs, errorCode);
            m_deviceErrorCode = errorCode;
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sAnyOtheEvent, event.id());
        break;
    }
}
