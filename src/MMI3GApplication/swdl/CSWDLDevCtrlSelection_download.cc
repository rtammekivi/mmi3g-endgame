/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN12CSwdlIntListC1Ev=0x08073e7c _ZN12CSwdlIntListD1Ev=0x0804d504 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN14CSwdlFlashInfoC1Ev=0x086abc90 _ZN14CSwdlFlashInfoD1Ev=0x086abbf0 _Znwj=0x0807e738 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN15CSwdlMessageKeyC1Eiii=0x086b3764 _ZN15CSwdlMessageKeyD1Ev=0x086b37a8 _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 _ZN19CSwdlDomainVersionsC1Ev=0x08607c94 _ZN19CSwdlDomainVersionsD1Ev=0x08607c60 _ZN19CSwdlDomainMapEntryC1ERKS_=0x0860a510 _ZN19CSwdlDomainMapEntryD1Ev=0x0860a544 _ZN20CSwdlDiagnosisExportC1Ev=0x0863985c */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlEventMessage.h"
#include "CSwdlFile.h"
#include "CSwdlFlashInfo.h"
#include "CSwdlHmiEvent.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sRequestGetVersionsConfig[] __asm__("s_095a6504");
extern const char sResponseGetVersionsStartConfig[] __asm__("s_095a6528");
extern const char sResponseGetVersionsVConfig[] __asm__("s_095a6554");
extern const char sResponseGetVersionsEndConfig[] __asm__("s_095a6584");
extern const char sRequestCheckedForPacketsStart[] __asm__("s_095a78a8");
extern const char sIGNORED[] __asm__("s_095a6bfc");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sRequestChecked[] __asm__("s_095a78f0");
extern const char sRequestCheckedEnd[] __asm__("s_095a7910");
extern const char sRequestFinalizedFor[] __asm__("s_095a6c1c");
extern const char sOK[] __asm__("s_095a6c0c");
extern const char sFailed[] __asm__("s_095a6c10");
extern const char sSetFinalizeForStart[] __asm__("s_095a6838");
extern const char sSetFinalizePacketConfig[] __asm__("s_095a6858");
extern const char sSetFinalizeEnd[] __asm__("s_095a6880");
extern const char sSetFinalizeIsNOTCalledForStartComponentNotAv[] __asm__("s_095a6898");
extern const char sSetFinalizeToEmpty[] __asm__("s_095a68e0");
extern const char sIsConfigCheckNecessary[] __asm__("s_095a6b40");
extern const char sIsConfigCheckNecessary2[] __asm__("s_095a6b5c");
extern const char sIsConfigCheckNecessaryWillCall[] __asm__("s_095a6b84");
extern const char sStartDependingDomainsNoPackets[] __asm__("s_095a6a54");
extern const char sStartDependingDomains[] __asm__("s_095a6a78");
extern const char sStartDependingDomainsDomainForIsRunning[] __asm__("s_095a6a98");
extern const char sAbortOld[] __asm__("s_095a6804");
extern const char sRequestReset4[] __asm__("s_095a6810");
extern const char sResetWasSkipped[] __asm__("s_095a6824");
extern const char sTriggerRebootAfterPrepareUserSWDL[] __asm__("s_095a6d10");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sStartDownloadRestartBolo[] __asm__("s_095a6d38");
extern const char sDVDSpecialModeIsActive[] __asm__("s_095a6d54");
extern const char sStartDownloadErrorSavingPersistentUpdateInfo[] __asm__("s_095a6de4");
extern const char sNothingToDoInternallyCheckingTheSummary2[] __asm__("s_095a6e1c");
extern const char sOpen[] __asm__("s_095a602c");
extern const char sNewline[] __asm__("s_095a61ac");
extern const char sClose[] __asm__("s_095a6030");
extern const char sNeedMuIocBoloMode[] __asm__("s_095a6034");
extern const char sTrue[] __asm__("s_095a6058");
extern const char sPhase3Device[] __asm__("s_095a6048");

void *operator new(unsigned size) throw();

extern int consistencyChecked __asm__("d_09a38420");
extern int isUserAbort __asm__("d_09a38418");

void CSWDLDevCtrlSelection::requestGetVersions()
{
    CHBTrace trace(&tiSelection);
    trace.info(sRequestGetVersionsConfig);
    CSwdlStringList names;
    CSwdlIntList majors;
    CSwdlIntList minors;
    CSwdlIntList patches;
    trace.info(sResponseGetVersionsStartConfig);
    for (int i = 0; i < m_domainMap.count(); i++) {
        CSwdlDomainMapEntry entry(m_domainMap.at(i));
        CHBString name(entry.m_domain);
        int major = entry.m_version.major();
        int minor = entry.m_version.minor();
        int patch = entry.m_version.patch();
        names.append(name);
        majors.append(major);
        minors.append(minor);
        patches.append(patch);
        if (trace.isEnabled(64))
            trace.debug(sResponseGetVersionsVConfig, name.c_str(), major, minor, patch);
    }
    trace.info(sResponseGetVersionsEndConfig);
    CSPSwdlClientClient::responseGetVersions(names, majors, minors, patches);
}

void CSWDLDevCtrlSelection::requestChecked(const CHBString &domain, const CSwdlStringList &packets,
                                           const CSwdlIntList &results)
{
    CHBTrace trace(&tiSelection);
    int ignored = 0;
    const CHBString &checkedDomain = CSPSwdlClientClient::checkedDomain();
    if (m_domainIndex <= 0 || m_domainIndex - 1 >= m_domainNames.count() || m_domainNames[m_domainIndex - 1] != domain
        || CSPSwdlClientClient::checkState() != 2 || checkedDomain != domain)
        ignored = 1;
    if (trace.isEnabled(64))
        trace.debug(sRequestCheckedForPacketsStart,
                    ignored ? sIGNORED : sText0, domain.c_str(), packets.count(), m_domainIndex,
                    m_domainNames[m_domainIndex - 1].c_str(), CSPSwdlClientClient::checkState() == 2,
                    checkedDomain.c_str());
    for (int i = 0; i < packets.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sRequestChecked, i, packets[i].c_str(), checkText(results.at(i)).c_str());
    }
    trace.info(sRequestCheckedEnd);
    if (!ignored) {
        m_checkTimer.stop();
        m_checkTime = 0;
        m_domainPackets.insert(domain, packets);
        m_domainResults.insert(domain, results);
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->metaInfo()->setChecked(domain, packets, results, 1);
        if (!startConfigCheck())
            CSPHSwdlSelectionStub::responseStartDownload(1, sText0);
    }
}

void CSWDLDevCtrlSelection::requestFinalized(const CHBString &domain, const int &result)
{
    CHBTrace trace(&tiSelection);
    int ignored = 0;
    const CHBString &finalizedDomain = CSPSwdlClientClient::finalizedDomain();
    if (m_domainIndex <= 0 || m_domainIndex - 1 >= m_domainNames.count() || m_domainNames[m_domainIndex - 1] != domain
        || CSPSwdlClientClient::finalizeState() != 2 || finalizedDomain != domain)
        ignored = 1;
    if (trace.isEnabled(64))
        trace.debug(sRequestFinalizedFor, ignored ? sIGNORED : sText0,
                    domain.c_str(), result ? sOK : sFailed, m_domainIndex,
                    m_domainNames[m_domainIndex - 1].c_str(), CSPSwdlClientClient::finalizeState() == 2,
                    finalizedDomain.c_str());
    if (!ignored) {
        m_finalizeTimer.stop();
        if (!prepareDomains())
            onDomainsFinalized();
    }
}

int CSWDLDevCtrlSelection::prepareDomains()
{
    CHBTrace trace(&tiSelection);
    while (m_domainIndex < m_domainNames.count()) {
        CSwdlDomainVersions versions;
        versions.m_domain = m_domainNames[m_domainIndex];
        collectUsedComponents(versions);
        if (m_domainMap.indexOf(versions.m_domain) != -1) {
            if (trace.isEnabled(64))
                trace.debug(sSetFinalizeForStart, versions.m_domain.c_str());
            for (int i = 0; i < versions.m_versions.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sSetFinalizePacketConfig, versions.m_components[i].c_str(),
                                versions.m_versions[i].c_str());
            }
            trace.info(sSetFinalizeEnd);
            CSPSwdlClientClient::requestFinalize(versions);
            m_finalizeTimer.start(85000, 1);
            m_domainIndex++;
            return 1;
        }
        trace.error(sSetFinalizeIsNOTCalledForStartComponentNotAv,
                    versions.m_domain.c_str());
        m_domainIndex++;
    }
    trace.info(sSetFinalizeToEmpty);
    CSwdlDomainVersions none;
    CSPSwdlClientClient::requestFinalize(none);
    return 0;
}

void CSWDLDevCtrlSelection::onDomainsFinalized()
{
    CHBTrace trace(&tiSelection);
    if (CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl() && m_phase == 4) {
        showProgressScreen();
        CSPSwdlPresCtrlClient::setActive(0);
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->metaInfo()->setPrepared(1);
        markDevicesDone();
        CASWDLDirectory *directory = container->directory();
        directory->setLines(m_updateLines);
        CASWDLDeviceTable *devices = container->deviceTable();
        for (short i = 0; i < devices->count(); i++)
            directory->prepareDevice(container, devices, devices->at(i).name(), 1);
        return;
    } else {
        CASWDownloadCtrlDataContainer::instance()->cancel(0);
        if (!isUserAbort)
            createEventMessage(CSwdlMessageKey(16, 0, 0))->send();
    }
}

int CSWDLDevCtrlSelection::isConfigCheckNecessary()
{
    CHBTrace trace(&tiSelection);
    m_domainNames.clear();
    if (trace.isEnabled(64))
        trace.debug(sIsConfigCheckNecessary, m_domains.count());
    for (int i = 0; i < m_domains.count(); i++) {
        CSwdlDomain &domain = m_domains[i];
        const CHBString &name = domain.m_name;
        if (trace.isEnabled(64))
            trace.debug(sIsConfigCheckNecessary2, domain.m_name.isEmpty(),
                        m_domainNames.indexOf(name), m_domainMap.indexOf(name),
                        m_domains[i].m_packet.c_str());
        if (domain.m_name.length() && m_domainNames.indexOf(name) == -1
            && m_domainMap.indexOf(name) != -1) {
            if (trace.isEnabled(64))
                trace.debug(sIsConfigCheckNecessaryWillCall, m_domains[i].m_name.c_str());
            m_domainNames.append(m_domains[i].m_name);
        }
    }
    return m_domainNames.count() > 0;
}

int CSWDLDevCtrlSelection::startDependingDomains()
{
    CHBTrace trace(&tiSelection);
    if (m_domains.count() == 0) {
        trace.info(sStartDependingDomainsNoPackets);
        return 0;
    }
    int isWaiting = 0;
    for (int i = 0; i < m_domains.count(); i++) {
        if (m_domainMap.indexOf(m_domains[i].m_name) == -1) {
            isWaiting = 1;
            int service = m_domains[i].m_service;
            int instance = m_domains[i].m_instance;
            if (trace.isEnabled(64))
                trace.debug(sStartDependingDomains, m_domains[i].m_name.c_str(), service, instance);
            if ((service != -1 && instance != -1) != 0)
                CSPSwdlDomainStarter::requestStart(int(service), int(instance));
        } else if (trace.isEnabled(64)) {
            trace.debug(sStartDependingDomainsDomainForIsRunning, m_domains[i].m_name.c_str());
        }
    }
    return isWaiting;
}

void CSWDLDevCtrlSelection::requestGetFlashState()
{
    CSPHSwdlSelectionStub::acceptGetFlashState();
    int allowed = 1;
    int errors = 0;
    if (!consistencyChecked) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        CSwdlFlashInfo info;
        if ((CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl()) || m_isDiagnosis) {
            errors |= 32;
            allowed = 0;
        }
        if (container->isBoloModeActive())
            errors |= 16;
        if (!info.isVariantValid())
            errors |= 8;
        if (hasFailed(info.verify(changedFiles())))
            errors |= 2;
        if (!info.isFpgaValid())
            errors |= 4;
    }
    if (!errors)
        errors = 1;
    CSPHSwdlSelectionStub::responseGetFlashState(errors, allowed, sText0, 0);
}

void CSWDLDevCtrlSelection::requestReset()
{
    CHBTrace trace(&tiSelection);
    CSPHSwdlSelectionStub::acceptReset();
    backupUpdateFile(sAbortOld);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlInputFile input;
    if (hasFailed(container->abortReason(0).isEmpty())) {
        container->logAbort(m_75c, m_reader.userSwdlId(), input.exists(userUpdateFile(), 0) ^ 1);
        container->writeLog();
        container->closeLog();
        container->removeOldLogs();
    }
    if (!m_skipReset) {
        trace.info(sRequestReset4);
        container->variant()->reboot(0, 0);
    } else {
        trace.info(sResetWasSkipped);
        container->variant()->setUserSwdlActive(0);
        createHmiEvent(CSwdlHmiEventData(1, 0, 0, sText0, sText0, 0, 0))->send();
        createHmiEvent(CSwdlHmiEventData(8, 0, 0, sText0, sText0, 0, 0))->send();
    }
}

void CSWDLDevCtrlSelection::prepareDownload()
{
    CHBTrace trace(&tiSelection);
    if (CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl()) {
        if (m_734) {
            trace.info(sTriggerRebootAfterPrepareUserSWDL);
            showRebootScreen();
            m_rebooting = 2;
            m_popupTimer.start(5000, 1);
        } else {
            if (!importUpdateFile()) {
                showPopup(9, 0, sText0);
                return;
            }
            m_phase = 2;
            if (!m_diagnosis) {
                m_diagnosis = new CSwdlDiagnosisExport;
                if (!m_diagnosis)
                    hbAssert(4990, sCSWDLDevCtrlSelectionCpp);
            }
            m_diagnosis->start(1, m_updateLines);
            readStartMedium();
            m_downloadPending = 1;
            reportDiagnosis(1);
        }
    } else {
        showRebootScreen();
        m_rebooting = 2;
        if (updatePhase(0) == 3) {
            trace.info(sStartDownloadRestartBolo);
            m_rebooting = 3;
        }
        m_popupTimer.start(5000, 1);
    }
}

void CSWDLDevCtrlSelection::onDiagnosisTimer()
{
    if (m_rebooting) {
        m_popupTimer.start(5000, 1);
    } else if (m_downloadPending) {
        m_downloadPending = 0;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->continueDownload();
        container->metaInfo()->start();
    } else if (m_resumePending) {
        m_resumePending = 0;
        resumeDownload();
    }
}

void CSWDLDevCtrlSelection::onMetaInfoLines()
{
    CHBTrace trace(&tiSelection);
    m_selections = 0;
    m_popupTimer.stop();
    if (!m_reader.import(m_updateLines)) {
        showPopup(9, 0, sText0);
    } else {
        m_75c = m_reader.userSwdl() && m_reader.userSwdlMedium();
        if (m_75c)
            m_userSwdlMedium = m_reader.userSwdlMedium();
        if (isDvdSpecialMode()) {
            trace.warning(sDVDSpecialModeIsActive);
            readStartMedium();
            markDevicesDone();
            resumeDownload();
        } else {
            createHmiEvent(CSwdlHmiEventData(3, 0, 0, sText0, sText0, 0, 0))->send();
            m_624 = 0;
            m_reader.start(m_reader.path(), 0);
        }
    }
}

void CSWDLDevCtrlSelection::requestStartUserSwdl()
{
    CHBTrace trace(&tiSelection);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->selectRelease(container->selectedRelease());
    if (!selectUserSwdl()) {
        if (isUpdateNecessary()) {
            m_reader.countAttempt();
            if (collectDomains()) {
                m_domainIndex = 0;
                m_734 = 0;
                prepareNextDomain();
            } else {
                if (hasFailed(savePersistentInfo(updateFile(), 0))) {
                    trace.error(sStartDownloadErrorSavingPersistentUpdateInfo);
                    createHmiEvent(CSwdlHmiEventData(6, 0, 9, 0, sText0, 0, 0))->send();
                } else {
                    prepareDownload();
                }
            }
        } else if (!checkRetry()) {
            if (m_phase == 1)
                hbAssert(4898, sCSWDLDevCtrlSelectionCpp);
            trace.info(sNothingToDoInternallyCheckingTheSummary2);
            CSPSwdlSummaryClient::setMode(2);
            CSPSwdlSummaryClient::requestSummary();
        }
    }
}

void CSWDLDevCtrlSelection::collectOtherDevices(CSwdlFileLineList &lines)
{
    CSwdlFileLineList devices = CASWDownloadCtrlDataContainer::instance()->boloDevices();
    if (devices.count() > 0) {
        for (int i = 0; i < m_updateLines.count(); i++) {
            CSwdlString line(m_updateLines[i]);
            if (line.contains(sOpen, 0)) {
                for (int j = 0; j < devices.count(); j++) {
                    if (hasFailed(line.contains(sOpen + devices.at(j), 0))) {
                        lines.append(toSwdlString(m_updateLines[i] + sNewline));
                        break;
                    }
                }
            }
        }
    }
}

void CSWDLDevCtrlSelection::collectBoloDevices(CSwdlFileLineList &lines)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLDeviceTable *devices = container->deviceTable();
    CASWDLIniFile *file = container->metaInfoFile();
    for (int i = 0; i < devices->count(); i++) {
        CASWDLDeviceEntry &device = devices->at(i);
        CSwdlString value = file->value(sOpen + device.name() + sClose, sNeedMuIocBoloMode);
        if (value == sTrue)
            lines.append(sPhase3Device + device.name() + sNewline);
    }
}
