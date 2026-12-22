/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlRequestGuardC1ERK9CHBString=0x0862383c _ZN17CSwdlRequestGuardD1Ev=0x08623850 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN17CSwdlFileLineListC1Eii=0x0860f394 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiProcessTimer __asm__("d_09ce3288");
extern const CHBTraceInfo tiStartSwUpdate __asm__("d_09ce32f4");
extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");
extern const CHBString productionModeFile __asm__("d_09ce31bc");
extern int productionRetries __asm__("d_09a38438");

extern const char sText0[] __asm__("s_095a9218");
extern const char sProcessTimerWaitForDevicesAfterRestart[] __asm__("s_095a9984");
extern const char sProcessTimerReadMetainfoAndUpdateDeviceInfo[] __asm__("s_095a99b0");
extern const char sProcessTimerSummary[] __asm__("s_095a99e0");
extern const char s1[] __asm__("s_095a99f8");
extern const char sNotOKPerform3FingerReset[] __asm__("s_095a99fc");
extern const char sOKPerform3FingerReset[] __asm__("s_095a9a1c");
extern const char sSummary[] __asm__("s_095a9a38");
extern const char sUnhandledTimerEvent[] __asm__("s_095a9a40");
extern const char sTimeoutForGettingINICVersionUse0[] __asm__("s_095a9a58");
extern const char sHBpersistenceSWDLRegionTxt[] __asm__("s_095a9a84");
extern const char sZ[] __asm__("s_095a9aa4");
extern const char sProductionSWDLReconnectionRetriesFailedWeGiv[] __asm__("s_095a9aa8");
extern const char sProductionSWDLReconnectionFailedIssueRebootA[] __asm__("s_095a9ae8");
extern const char sRequestStartSwUpdate[] __asm__("s_095a9c28");
extern const char sCSWDLDevCtrlRequestStartSwUpdateWrongPhase[] __asm__("s_095a9c40");
extern const char sSlash[] __asm__("s_095a8e78");
extern const char sSkipMetaCRC[] __asm__("s_095a9c74");
extern const char sMetafileCRCSkip[] __asm__("s_095a9c80");
extern const char sMetafileCRC[] __asm__("s_095a9530");
extern const char sCommon[] __asm__("s_095a9548");
extern const char sMetafilechecksum[] __asm__("s_095a9554");
extern const char sNewline[] __asm__("s_095a9260");
extern const char sExportError[] __asm__("s_095a9c94");
extern const char sExportData[] __asm__("s_095a9ca4");
extern const char sError[] __asm__("s_095a9cb0");
extern const char sAutomaticReboot[] __asm__("s_095a9bf0");
extern const char sPleaseWaitForReboot[] __asm__("s_095a9c04");
extern const char sAutoReboot[] __asm__("s_095a9c1c");

void mountPersistence() __asm__("FUN_0860c12c");

void CSWDLDevCtrl::processTimer(int timer)
{
    CHBTrace trace(&tiProcessTimer);
    if (m_retryTimer.isExpired(timer)) {
        if (m_errorText.length() != 0) {
            reportError(sText0);
        } else if (m_reconnects != 0 && !m_importStarted) {
            trace.info(sProcessTimerWaitForDevicesAfterRestart);
            waitForDevices();
        } else if (m_retries != 0) {
            trace.info(sProcessTimerReadMetainfoAndUpdateDeviceInfo);
            readMetaInfo();
        } else if (m_phase == 4) {
            trace.info(sProcessTimerSummary);
            responseUpdateDlError(s1, 0, 0, sText0, 0);
            dataContainer->reset(1);
            CHBString result;
            if (dataContainer->directory()->isAnyVersionWrong()) {
                responseDownloadResult(1);
                result = sNotOKPerform3FingerReset;
            } else {
                responseDownloadResult(0);
                result = sOKPerform3FingerReset;
            }
            responseUpdateDlError(sSummary, 100, 255, result, 0);
        } else {
            trace.warning(sUnhandledTimerEvent);
        }
    } else if (m_mostTimer.isExpired(timer)) {
        trace.error(sTimeoutForGettingINICVersionUse0);
        dataContainer->setMostState(0);
        m_received |= 1 << RECEIVED_MOST_STATE;
    } else if (m_startupTimer.isExpired(timer)) {
        requestSystemInfo();
    } else if (m_timer4bc.isExpired(timer)) {
    } else if (m_eraseTimer.isExpired(timer)) {
        CSPHOnOffClient::requestReboot(m_eraseResult ? 2 : 1);
    } else if (m_regionTimer.isExpired(timer)) {
        int changed = 1;
        CSwdlString path(sHBpersistenceSWDLRegionTxt);
        {
            CSwdlInputFile file;
            unsigned char region = 0;
            if ((file.open(path + CSwdlString(sZ), 0, 1) && file.get(region) &&
                 dataContainer->variant()->region() == region) != 0)
                changed = 0;
        }
        if (changed) {
            CSwdlOutputFile file;
            file.truncate(path);
            file.open(path, 0);
            file.put(dataContainer->variant()->region());
        }
    } else if (m_timer4ec.isExpired(timer)) {
        createPresentationControls();
    } else if (m_downloadTimer.isExpired(timer)) {
        mountPersistence();
        CSwdlInputFile input;
        input.open(CSwdlString(productionModeFile), 1, 1);
        unsigned char retries = 254;
        input.get(retries);
        input.close();
        CSwdlOutputFile file;
        if (retries > 3) {
            trace.error(sProductionSWDLReconnectionRetriesFailedWeGiv, retries);
            file.remove(CSwdlString(productionModeFile));
        } else {
            trace.error(sProductionSWDLReconnectionFailedIssueRebootA, retries);
            file.open(CSwdlString(productionModeFile), 1);
            retries++;
            file.put(retries);
            CSPHOnOffClient::requestReboot(1);
        }
    }
}

void CSWDLDevCtrl::requestStartSwUpdate()
{
    CHBTrace trace(&tiStartSwUpdate);
    CSwdlRequestGuard guard(sRequestStartSwUpdate);
    CSPHSWDownloadStubDebug::requestStartSwUpdate();
    setDownloadState(3, false);
    CSPSwdlDevCtrlDebug::setDownloadMode(1);
    CSPSwdlDevCtrlDebug::setDownloadRunning(1);
    if ((m_phase != 1 && m_phase != 4) != 0) {
        trace.info(sCSWDLDevCtrlRequestStartSwUpdateWrongPhase, m_phase);
        return;
    }
    setDmState(1);
    int failed = 0;
    if (m_phase == 1) {
        saveUpdateFile();
        CSwdlOutputFile file;
        if (file.open(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName), 1)) {
            if (dataContainer->metaInfoFile()->hasKey(CSwdlString(sSkipMetaCRC))) {
                if (hasFailed(file.write(CSwdlString(sMetafileCRCSkip))))
                    failed = 1;
            } else {
                CSwdlString text;
                text.append(sMetafileCRC)
                    .append(dataContainer->metaInfoFile()->value(CSwdlString(sCommon),
                                                                 CSwdlString(sMetafilechecksum)))
                    .append(sNewline);
                if (!file.write(text))
                    failed = 1;
            }
            CSwdlFileLineList lines(1, 1);
            CASWDLDeviceTable *table = dataContainer->deviceTable();
            if (!m_reader.exportTo(lines, 0, 0, 0))
                failed = 1;
            else
                table->exportLines(lines, m_lines);
            for (int i = 0; i < lines.count(); i++) {
                if (!file.write(lines.at(i))) {
                    failed = 1;
                    break;
                }
            }
            file.close();
        } else {
            failed = 1;
        }
    } else if (m_phase == 4) {
        m_retryTimer.stop();
        if (!resetDoneDevices())
            failed = 1;
    }
    if (failed) {
        CSwdlOutputFile file;
        file.rename(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName),
                    CSwdlString(swdlDirectory + CHBString(sExportError) + updateFileName));
        responseUpdateDlError(sExportData, 0, 255, sError, 0);
        responseDownloadResult(1);
    } else {
        int phase = determinePhase();
        if (phase == 2) {
            responseUpdateDlError(sAutomaticReboot, 0, 255, sPleaseWaitForReboot, 0);
            CSPHOnOffClient::requestReboot(1);
        } else if (phase == 3) {
            responseUpdateDlError(sAutoReboot, 0, 255, sPleaseWaitForReboot, 0);
            CSPHOnOffClient::requestReboot(2);
        }
    }
}

void CSWDLDevCtrl::setProductionMode(const int &enable)
{
    CSPSwdlDevCtrlDebug::requestSetProductionMode(enable);
    CSPSwdlDevCtrlDebug::traceProductionModeResult(enable);
    CSPSwdlDevCtrlDebug::setProductionModeValid(1);
    m_downloadTimer.stop();
    productionRetries = 0;
    CSwdlOutputFile file;
    if (enable) {
        CSwdlInputFile marker;
        if (hasFailed(marker.exists(CSwdlString(productionModeFile), 0))) {
            mountPersistence();
            file.open(CSwdlString(productionModeFile), 1);
            file.put(0);
        }
    } else {
        mountPersistence();
        file.remove(CSwdlString(productionModeFile));
    }
}

