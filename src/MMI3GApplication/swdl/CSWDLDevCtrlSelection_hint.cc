/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 _ZN16CSwdlVersionInfoC1Ev=0x0907b514 _ZN20CSwdlVersionInfoListC1Ev=0x0860a714 _ZN20CSwdlVersionInfoListD1Ev=0x0860cb28 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"
#include "CSwdlHmiEvent.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sTODO[] __asm__("s_095a5ee4");
extern const char sCloseEquals[] __asm__("s_095a63c4");
extern const char sIGNORE[] __asm__("s_095a62a0");
extern const char sText2e9[] __asm__("s_095a7150");
extern const char sColon[] __asm__("s_095a65d0");
extern const char sConnectFailedForActiveRetryFocusIndicate[] __asm__("s_095a7164");
extern const char sTextd6[] __asm__("s_095a715c");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sProcessDownloadFinishedCurrentPhaseMEDIUMCRI[] __asm__("s_095a71c8");
extern const char sProcessDownloadFinishedCurrentPhase[] __asm__("s_095a7208");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sInternallyCheckingTheSummary[] __asm__("s_095a7238");
extern const char sIgnoredBoloResetRequestedProcessHint[] __asm__("s_095a725c");
extern const char sProcessHint[] __asm__("s_095a7290");
extern const char sNumber[] __asm__("s_095a5a8c");
extern const char sCancel[] __asm__("s_095a72a4");
extern const char sCancelImport[] __asm__("s_095a72ac");
extern const char sCancelSwitchMedium[] __asm__("s_095a72bc");

extern "C" int sscanf(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");

int CSWDLDevCtrlSelection::checkConnections()
{
    CHBTrace trace(&tiSelection);
    CSwdlStringList names;
    if (m_phase == 3) {
        for (unsigned short i = 0; i < m_updateLines.count(); i++) {
            CHBString &line = m_updateLines[i];
            if (line.at(0) == '[') {
                CHBStringIterator it = line.find(sTODO);
                if (it != line.end()) {
                    CHBString start = line.left(it);
                    CHBString device = start.mid(start.length() - 1);
                    if (isThirdPhaseDevice(device, m_updateLines) && !isConnected(device)) {
                        CHBString name = deviceName(device);
                        if (names.indexOf(name) == -1)
                            names.append(name);
                    }
                }
            }
        }
    } else if (m_phase == 2) {
        for (unsigned short i = 0; i < m_updateLines.count(); i++) {
            CHBString &line = m_updateLines[i];
            if (line.at(0) == '[') {
                CHBStringIterator it = line.find(sTODO);
                if (it != line.end()) {
                    CHBString start = line.left(it);
                    CHBString device = start.mid(start.length() - 1);
                    if (!isThirdPhaseDevice(device, m_updateLines) && !isDeviceName(device) && !isConnected(device)) {
                        CHBString name = deviceName(device);
                        if (names.indexOf(name) == -1)
                            names.append(name);
                    }
                }
            }
        }
    } else if (m_phase == 4) {
        for (unsigned short i = 0; i < m_updateLines.count(); i++) {
            CHBString &line = m_updateLines[i];
            if (line.at(0) == '[') {
                CHBStringIterator it = line.find(sCloseEquals);
                if (it != line.end()) {
                    CHBString start = line.left(it);
                    CHBString device = start.mid(start.length() - 1);
                    if (line.mid(line.length() - device.length() - 3).left(6) == sIGNORE) {
                        if (m_phase == 4) {
                            char type[32];
                            unsigned instance;
                            sscanf(device.c_str(), sText2e9, type, &instance);
                            CSwdlString entry = CSwdlString(type).append(sColon).append(instance);
                            if (m_ignoredDevices.indexOf(entry) == -1)
                                m_ignoredDevices.append(entry);
                        }
                        continue;
                    }
                    if (!isDeviceName(device) && !isConnected(device)) {
                        CHBString name = deviceName(device);
                        if (names.indexOf(name) == -1)
                            names.append(name);
                    }
                }
            }
        }
    } else {
        return 0;
    }
    if (names.count() > 0)
        trace.error(sConnectFailedForActiveRetryFocusIndicate, names[0].c_str(),
                    names.count() > 1 ? sTextd6 : sText0, m_isNewDsi, m_selections, m_hasFocus, m_654);
    if ((unsigned)m_selections > 19 && m_hasFocus) {
        if (names.count() > 0) {
            if (!m_654 || (names == m_missingDevices) != 1) {
                showPopup(5, 0, sText0);
                m_654 = 1;
            }
        } else {
            hidePopup(5);
        }
    }
    if (m_hasFocus)
        m_missingDevices = names;
    createHmiEvent(CSwdlHmiEventData(7, &names, 0, sText0, sText0, 0, 0))->send();
    return names.count() == 0;
}

void CSWDLDevCtrlSelection::onDownloadFinished()
{
    CHBTrace trace(&tiSelection);
    int isCritical = 0;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (container->isCriticalEventPending()) {
        trace.warning(sProcessDownloadFinishedCurrentPhaseMEDIUMCRI, m_phase);
        isCritical = 1;
        container->confirmCriticalEvent();
    }
    if (m_phase == 2)
        setCopyState(1, container->hasFailedDevices() || isCritical, sText0, 0, sText0);
    else if (m_phase == 3)
        setCopyState(0, 1, sText0, 0, sText0);
    int phase = updatePhase(0);
    trace.info(sProcessDownloadFinishedCurrentPhase, m_phase, phase);
    int isChanged = m_phase != phase;
    if (!isChanged && m_phase < 4) {
        markDevicesDone();
        readStartMedium();
        resumeDownload();
    } else if (phase == 2) {
        showRebootScreen();
        m_rebooting = 2;
    } else if (phase == 3) {
        showRebootScreen();
        m_rebooting = 3;
    } else if (phase == 4) {
        container->logPhase();
        if (m_phase != 4 && !(CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl())) {
            showRebootScreen();
            m_rebooting = 2;
        } else if (m_phase == 2 && CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl()) {
            m_phase = 4;
            markDevicesDone();
            m_domains = container->metaInfo()->domains(0);
            if (isConfigFinalizeNecessary()) {
                m_domainIndex = 0;
                if (!startDependingDomains()) {
                    if (!prepareDomains())
                        onDomainsFinalized();
                } else {
                    m_domainTimer.start(15000, 1);
                }
            } else {
                onDomainsFinalized();
            }
        } else {
            if (m_phase != 4)
                hbAssert(989, sCSWDLDevCtrlSelectionCpp);
            CSwdlInputFile file;
            if (m_75c && file.exists(userUpdateFile(), 0)) {
                trace.info(sInternallyCheckingTheSummary);
                CSPSwdlSummaryClient::setMode(2);
                CSPSwdlSummaryClient::requestSummary();
            } else {
                showProgressScreen();
                CSPSwdlPresCtrlClient::setActive(0);
            }
        }
    }
}

void CSWDLDevCtrlSelection::onHint(const CSwdlHintEvent &event)
{
    CHBTrace trace(&tiSelection);
    const CSwdlHint &data = event.m_event;
    int hint = data.id();
    if (m_boloRequested) {
        trace.info(sIgnoredBoloResetRequestedProcessHint, hint, m_isNewDsi);
        return;
    }
    trace.info(sProcessHint, hint, m_isNewDsi);
    if (!m_isNewDsi) {
        if (hint != 28)
            return;
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (hint == 3) {
        if (container->hasFailedDevices() || !container->metaInfo()->start())
            finishDownload();
    } else if (hint == 32) {
        finishDownload();
    } else if (hint == 47) {
        reportCopyProgress(data.text());
        container->variant()->reportProgress(5, 0, sText0, 0);
    } else if (hint == 2) {
        onMetaInfo(1);
    } else if (hint == 1) {
        onMetaInfoParsed();
    } else if (hint == 28) {
        CSwdlFileLineList &lines = container->versionLines();
        CSwdlVersionInfoList versions;
        for (int i = 0; i < lines.count(); i++) {
            CSwdlVersionInfo info;
            int pos = ((const CSwdlFileLineList &)lines)[i].lastIndexOf(sColon, 0);
            info.m_name = ((const CSwdlFileLineList &)lines)[i].mid(pos + 1).c_str();
            int version = 0;
            sscanf(((const CSwdlFileLineList &)lines)[i].c_str(), sNumber, &version);
            info.m_version = version;
            versions.append(info);
        }
        CSPHSwdlSelectionStub::responseGetInstalledVersions(versions);
    } else if (hint == 37) {
        m_selections = 0;
        m_popupTimer.stop();
        if (m_phase < 4) {
            setCopyState(1, 1, sText0, 0, sText0);
            finishDownload();
        } else {
            onMetaInfoLines();
        }
    } else if (hint == 36) {
        onMetaInfoLines();
    } else if (hint == 38) {
        CSPHSwdlSelectionStub::reportUpdateNecessary(data.value() == 1);
    } else if (hint == 39) {
        reportCopyFinished(data.text(), event.m_event.m_instance);
    } else if (hint == 40) {
        createHmiEvent(CSwdlHmiEventData(3, 0, 0, sText0, sText0, 0, 0))->send();
        m_reader.start(m_reader.path(), 0);
    } else if (hint == 41) {
        backupUpdateFile(sCancel);
        restart();
    } else if (hint == 42) {
        backupUpdateFile(sCancelImport);
        restart();
    } else if (hint == 35) {
        m_744 = 1;
        m_reader.cancel();
    } else if (hint == 48) {
        int phase = m_phase;
        if (phase == 4) {
            backupUpdateFile(sCancelSwitchMedium);
            restart();
        } else {
            m_744 = 0;
            onDownloadFinished();
            m_diagnosis->start(phase == 2, m_updateLines);
            reportDiagnosis(0);
        }
    }
}
