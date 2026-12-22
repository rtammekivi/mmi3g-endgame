/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _Znwj=0x0807e738 _ZN15CSwdlMessageKeyC1Eiii=0x086b3764 _ZN15CSwdlMessageKeyD1Ev=0x086b37a8 _ZN19CSwdlDomainVersionsC1Ev=0x08607c94 _ZN19CSwdlDomainVersionsD1Ev=0x08607c60 _ZN19CSwdlDtcEnvironmentC1Ev=0x08c7aa10 _ZN19CSwdlDtcEnvironmentD1Ev=0x08c7aa60 _ZN18CSwdlMediaDetectorC1Ev=0x08636664 _ZN12CSwdlFileCrcC1Ei=0x08c7cd80 _ZN12CSwdlFileCrcD1Ev=0x08c7cdc0 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlEventMessage.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sUpdateTxt[] __asm__("s_095a63d8");
extern const char sAssemblyID[] __asm__("s_095a6008");
extern const char sAssemblyID2[] __asm__("s_095a63e8");
extern const char sReleaseName[] __asm__("s_095a63f8");
extern const char sCRC[] __asm__("s_095a6194");
extern const char sCRC2[] __asm__("s_095a6408");
extern const char sSkipCrcTrue[] __asm__("s_095a619c");
extern const char sMediumCriticalEventOccuredTrue[] __asm__("s_095a6414");
extern const char sCRCWrong[] __asm__("s_095a6438");
extern const char sCheckMediaDetector[] __asm__("s_095a644c");
extern const char sUseDSIv2True[] __asm__("s_095a6460");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sOverviewSummaryFailedFor[] __asm__("s_095a6bac");
extern const char sFinalVirtualMediumReachedUsingUpdateMain[] __asm__("s_095a6bcc");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sLIMITEDLIFETIMEREBOOTINGIsDeactivatedLostFoc[] __asm__("s_095a6c54");
extern const char sHBpersistenceSWDLSimulateUserSwdlTxt[] __asm__("s_095a6c94");
extern const char sSimulateUserSWDL[] __asm__("s_095a6cc0");
extern const char sUpdateConsistencyDtcConsistent[] __asm__("s_095a7468");
extern const char sUpdateConsistencyDtcInconsistent[] __asm__("s_095a7490");
extern const char sIgnoredBoloResetRequestedTimer[] __asm__("s_095a74b8");
extern const char sRequestReset[] __asm__("s_095a74e0");
extern const char sRequestResetSWDL[] __asm__("s_095a74f0");
extern const char sRequestResetBolo[] __asm__("s_095a7504");
extern const char sProcessTimerWaitForDevicesAfterRestart[] __asm__("s_095a7518");
extern const char sProcessTimerReadMetainfoAndUpdateDeviceInfo[] __asm__("s_095a7544");
extern const char sRequestReset2[] __asm__("s_095a7574");
extern const char sRequestResetBolo2[] __asm__("s_095a7588");
extern const char sLIMITEDLIFETIMEREBOOTINGIsDeactivated[] __asm__("s_095a75a0");
extern const char sSetCheckToEmptyTimeOutForComponent[] __asm__("s_095a75d0");
extern const char sSetFinalizeToEmptyTimeOutForComponent[] __asm__("s_095a7604");
extern const char sTimerCheckDomainsExpiredTryingToFinalizingAn[] __asm__("s_095a763c");
extern const char sTimerWaitForFocusExpiredStartUpdateNOW[] __asm__("s_095a7678");
extern const char sTimerWaitForFocusExpiredStillWaitingForProdu[] __asm__("s_095a76a8");

extern "C" int sscanf(const char *s, const char *format, ...);
void *operator new(unsigned size) throw();

extern int isLocked __asm__("d_09a38438");

class CSwdlFileCrc {
public:
    CSwdlFileCrc(int type);
    ~CSwdlFileCrc();
    void add(unsigned char value) __asm__("FUN_08c7cdf4");
    unsigned value() const { return m_value; }

private:
    int m_0[2];
    unsigned m_value;
};

int CSWDLDevCtrlSelection::importUpdateFile()
{
    CHBTrace trace(&tiSelection);
    int hasCriticalEvent = 0;
    m_updateLines.clear();
    m_updateLines.squeeze();
    CSwdlInputFile file;
    if (file.open(updateFile(), 1, 1)) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        CSwdlString line;
        unsigned expectedCrc = 0;
        int skipCrc = 0;
        while (file.readLine(line)) {
            if (trace.isEnabled(64))
                trace.debug(sUpdateTxt, line.c_str());
            m_updateLines.append(line.string());
            if (line.contains(sAssemblyID, 0)) {
                unsigned id = 0;
                sscanf(line.c_str(), sAssemblyID2, &id);
                container->setAssemblyId(id);
            } else if (line.contains(sReleaseName, 0)) {
                container->setReleaseName(line.mid(14));
            } else if (line.contains(sCRC, 0)) {
                sscanf(line.c_str(), sCRC2, &expectedCrc);
            } else if (line == sSkipCrcTrue) {
                skipCrc = 1;
            } else if (line == sMediumCriticalEventOccuredTrue) {
                hasCriticalEvent = 1;
            }
        }
        file.close();
        CSwdlFileCrc crc(1);
        int i;
        for (i = 0; i < m_updateLines.count(); i++) {
            CHBString &text = m_updateLines[i];
            if (!(text.find(sCRC) == text.begin())) {
                for (unsigned j = 0; j < (unsigned)text.length(); j++)
                    crc.add(text.at(j));
                crc.add('\n');
            }
        }
        if (!skipCrc && crc.value() != expectedCrc && expectedCrc) {
            trace.error(sCRCWrong, crc.value(), expectedCrc);
            m_updateLines.clear();
            return 0;
        }
        if (m_updateLines[0] == sCheckMediaDetector) {
            m_mediaDetector = new CSwdlMediaDetector;
            m_mediaDetector->start(m_updateLines, this, 1);
            return 1;
        }
        int isNewDsi = 0;
        for (i = 0; i < m_updateLines.count(); i++) {
            if (m_updateLines[i] == sUseDSIv2True) {
                isNewDsi = 1;
                break;
            }
        }
        if (!isNewDsi) {
            m_updateLines.clear();
            m_updateLines.squeeze();
            return 1;
        }
        m_isNewDsi = 1;
        m_hasCriticalEvent = hasCriticalEvent;
        if (hasCriticalEvent)
            CSPHSwdlSelectionStub::reportCriticalEvent(hasCriticalEvent);
        return 1;
    }
    return 0;
}

void CSWDLDevCtrlSelection::onOverview(const CSwdlStringList &names, const CSwdlIntList &results)
{
    CHBTrace trace(&tiSelection);
    if (!m_75c)
        hbAssert(4506, sCSWDLDevCtrlSelectionCpp);
    int succeeded = 1;
    for (int i = 0; i < results.count(); i++) {
        if (results.state(i) == 3) {
            succeeded = 0;
            trace.warning(sOverviewSummaryFailedFor, names[i].c_str());
            break;
        }
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    unsigned medium = m_reader.userSwdl();
    if (succeeded && medium < m_userSwdlMedium) {
        if (hasFailed(container->abortReason(0).isEmpty())) {
            container->logAbort(1, m_reader.userSwdlId(), 0);
            container->writeLog();
            container->closeLog();
            container->removeOldLogs();
        }
        m_760 = medium;
        checkRetry();
    } else {
        trace.info(sFinalVirtualMediumReachedUsingUpdateMain);
        if (succeeded) {
            checkFlashWritable();
            CSwdlOutputFile file;
            file.remove(updateFile());
            file.rename(userUpdateFile(), updateFile());
            updatePhase(0);
            markDevicesDone();
            CASWDLDeviceTable *devices = container->deviceTable();
            container->setState(23, sText0);
            CASWDLDirectory *directory = container->directory();
            directory->setLines(m_updateLines);
            for (short i = 0; i < devices->count(); i++)
                directory->prepareDevice(container, devices, devices->at(i).name(), 1);
            onDomainsFinalized();
        } else {
            showProgressScreen();
            CSPSwdlPresCtrlClient::setActive(0);
        }
    }
}

void CSWDLDevCtrlSelection::requestSetFocus(const int &focus)
{
    CHBTrace trace(&tiSelection);
    updateFocusFile(1, focus ^ 1);
    CSPHSwdlSelectionStub::acceptSetFocus(focus);
    m_isNewDsi = focus;
    m_hasFocus = focus;
    CSwdlEventMessage *message = createEventMessage(CSwdlMessageKey(m_hasFocus ? 30 : 31, 0, 0));
    message->send();
    if (!m_hasFocus && m_isRebootPending)
        trace.info(sLIMITEDLIFETIMEREBOOTINGIsDeactivatedLostFoc);
    m_reader.setSource(m_isNewDsi);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (!(CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl())) {
        container->reset(!focus);
        container->tasks()->setTimeoutFactor(focus ? 2 : 0);
    }
    if (!m_hasFocus) {
        if (m_isDiagnosis)
            hbAssert(685, sCSWDLDevCtrlSelectionCpp);
        m_phase = 1;
        container->setUserSwdlRunning(0);
        CSPHSwdlSelectionStub::setUserSwdl(0);
        CSPSwdlPresCtrlClient::setState(7, 0);
        CSPSwdlPresCtrlClient::setCancelable(0);
        container->reset(1);
        container->tasks()->setTimeoutFactor(0);
    }
    if (m_hasFocus && !isLocked && m_focusTimer.isActive()) {
        m_focusTimer.stop();
        onDomainsFinalized();
    }
    if (m_hasFocus) {
        CSwdlInputFile file;
        if (file.exists(sHBpersistenceSWDLSimulateUserSwdlTxt, 0)) {
            trace.info(sSimulateUserSWDL);
            requestSetUserSwdl(1);
        }
    }
}

void CSWDLDevCtrlSelection::updateConsistencyErrors()
{
    CHBTrace trace(&tiSelection);
    int isConsistent = 0;
    unsigned short errors = 0;
    checkConsistency(isConsistent, errors);
    if (isConsistent)
        trace.info(sUpdateConsistencyDtcConsistent, errors);
    else
        trace.error(sUpdateConsistencyDtcInconsistent, errors);
    m_errorMemory->setError(234, (errors & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(235, ((errors >> 1) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(236, ((errors >> 2) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(237, ((errors >> 3) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(238, ((errors >> 4) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(239, ((errors >> 5) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(240, ((errors >> 6) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(241, ((errors >> 7) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(242, ((errors >> 8) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(243, ((errors >> 9) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(244, ((errors >> 10) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(245, ((errors >> 11) & 1) ? 1 : 0, CSwdlDtcEnvironment());
    m_errorMemory->setError(246, ((errors >> 12) & 1) ? 1 : 0, CSwdlDtcEnvironment());
}

void CSWDLDevCtrlSelection::onTimer(int timer)
{
    CHBTrace trace(&tiSelection);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (m_boloRequested) {
        trace.info(sIgnoredBoloResetRequestedTimer);
        return;
    }
    if (m_popupTimer.isExpired(timer)) {
        if (m_rebooting == 1) {
            trace.info(sRequestReset);
            CASWDownloadCtrlDataContainer::instance()->variant()->reboot(0, 0);
        } else if (m_rebooting == 2) {
            trace.info(sRequestResetSWDL);
            CASWDownloadCtrlDataContainer::instance()->variant()->reboot(0, 1);
        } else if (m_rebooting == 3) {
            trace.info(sRequestResetBolo);
            CASWDownloadCtrlDataContainer::instance()->variant()->reboot(1, 1);
        } else if (m_popup) {
            showPopup(m_popup, m_popupArgument, sText0);
        } else if (m_selections) {
            trace.info(sProcessTimerWaitForDevicesAfterRestart);
            waitForDevices();
        } else if (m_retries) {
            trace.info(sProcessTimerReadMetainfoAndUpdateDeviceInfo);
            readMetaInfo();
        } else {
            int phase = updatePhase(0);
            if (phase == 2) {
                trace.info(sRequestReset2);
                CASWDownloadCtrlDataContainer::instance()->variant()->reboot(0, 1);
            } else if (phase == 3) {
                trace.info(sRequestResetBolo2);
                CASWDownloadCtrlDataContainer::instance()->variant()->reboot(1, 1);
            }
        }
    } else if (m_startTimer.isExpired(timer)) {
        if (m_limitedLifetime->isRebootAllowed() == 1) {
            if (m_hasFocus)
                m_isRebootPending = 1;
            else
                trace.info(sLIMITEDLIFETIMEREBOOTINGIsDeactivated);
        }
    } else if (m_checkTimer.isExpired(timer)) {
        if (trace.isEnabled(64))
            trace.debug(sSetCheckToEmptyTimeOutForComponent,
                        m_domainNames[m_domainIndex - 1].c_str());
        m_checkTime = 0;
        CSwdlDomainVersions none;
        CSPSwdlClientClient::requestCheck(none);
        const CHBString &domain = m_domainNames[m_domainIndex - 1];
        container->metaInfo()->setUnavailable(domain, 9);
        if (!startConfigCheck())
            CSPHSwdlSelectionStub::responseStartDownload(1, sText0);
    } else if (m_finalizeTimer.isExpired(timer)) {
        if (trace.isEnabled(64))
            trace.debug(sSetFinalizeToEmptyTimeOutForComponent,
                        m_domainNames[m_domainIndex - 1].c_str());
        CSwdlDomainVersions none;
        CSPSwdlClientClient::requestFinalize(none);
        if (!prepareDomains())
            onDomainsFinalized();
    } else if (m_domainTimer.isExpired(timer)) {
        trace.error(sTimerCheckDomainsExpiredTryingToFinalizingAn);
        if (!prepareDomains())
            onDomainsFinalized();
    } else if (m_focusTimer.isExpired(timer)) {
        if (!isLocked) {
            trace.error(sTimerWaitForFocusExpiredStartUpdateNOW);
            if (CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl()) {
                container->continueDownload();
                container->metaInfo()->start();
            } else {
                onDomainsFinalized();
            }
        } else {
            trace.error(sTimerWaitForFocusExpiredStillWaitingForProdu);
            m_focusTimer.start(1000, 1);
        }
    } else if (m_diagnosisTimer.isExpired(timer)) {
        if (!m_diagnosis)
            hbAssert(2318, sCSWDLDevCtrlSelectionCpp);
        if (!m_diagnosis->isRunning()) {
            m_diagnosisTimer.stop();
            onDiagnosisTimer();
        }
    } else if (m_consistencyTimer.isExpired(timer)) {
        if (!m_isNewDsi && !container->isDownloadStarted())
            updateConsistencyErrors();
    } else {
        CSPSwdlConfigClient::onConfigTimer(timer);
    }
}
