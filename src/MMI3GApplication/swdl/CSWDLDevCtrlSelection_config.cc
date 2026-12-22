/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN12CSwdlIntListC1Ev=0x08073e7c _ZN12CSwdlIntListD1Ev=0x0804d504 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 _ZN19CSwdlDomainVersionsC1Ev=0x08607c94 _ZN19CSwdlDomainVersionsD1Ev=0x08607c60 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"
#include "CSwdlHmiEvent.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sText271[] __asm__("s_095a6344");
extern const char sIsConfigFinalizeNecessary[] __asm__("s_095a6350");
extern const char sIsConfigFinalizeNecessaryAdd[] __asm__("s_095a6378");
extern const char sIsConfigFinalizeNecessaryNoPackets[] __asm__("s_095a639c");
extern const char sIsConfigPrepareNecessary[] __asm__("s_095a6ac8");
extern const char sIsConfigPrepareNecessary1[] __asm__("s_095a6ae8");
extern const char sIsConfigPrepareNecessaryWillCall[] __asm__("s_095a6b18");
extern const char sRequestPreparedFor[] __asm__("s_095a6fa8");
extern const char sIGNORED[] __asm__("s_095a6bfc");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sOK[] __asm__("s_095a6c0c");
extern const char sFailed[] __asm__("s_095a6fa0");
extern const char sStartDownloadErrorSavingPersistentUpdateInfo[] __asm__("s_095a6fe0");
extern const char sSetCheckForStart[] __asm__("s_095a6930");
extern const char sSetCheckPacketConfig[] __asm__("s_095a6950");
extern const char sSetCheckEnd[] __asm__("s_095a6974");
extern const char sSWDLConfigAgentStartTimercheck[] __asm__("s_095a6988");
extern const char sSetCheckToEmptyComponentNotRegistered[] __asm__("s_095a69ac");
extern const char sSetCheckToEmpty[] __asm__("s_095a69e4");
extern const char sResumeDownloadPhase[] __asm__("s_095a6cd4");
extern const char sMediaID[] __asm__("s_095a6cf0");
extern const char sCSWDLDevCtrlSelectionSetNotificationToErrorM[] __asm__("s_095a6474");
extern const char sSoftwareDownloadSelection[] __asm__("s_095a64ac");
extern const char sCSWDLDevCtrlSelectionKillNotificationToError[] __asm__("s_095a64c8");
extern const char sDIR[] __asm__("s_095a5cfc");
extern const char sUnsigned[] __asm__("s_095a5d00");
extern const char sUseHighestSubdir[] __asm__("s_095a67d4");
extern const char sNoHighestSubdirFound[] __asm__("s_095a67ec");

extern "C" int sscanf(const char *s, const char *format, ...);

extern int isLocked __asm__("d_09a38438");

CSwdlStringList CSWDLDevCtrlSelection::changedFiles()
{
    CSwdlStringList files;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLDeviceTable *devices = container->deviceTable();
    CSwdlString ownName(container->variant()->deviceName());
    for (int i = 0; i < devices->count(); i++) {
        if (devices->at(i).name() == ownName) {
            CASWDLModuleInfoList &modules = devices->at(i).modules();
            for (int j = 0; j < modules.count(); j++) {
                if (modules.at(j).m_type != 2)
                    hbAssert(5450, sCSWDLDevCtrlSelectionCpp);
                if (!modules.at(j).m_isUnchanged)
                    files.append(modules.at(j).name().c_str());
            }
        }
    }
    return files;
}

int CSWDLDevCtrlSelection::isUpdateNecessary()
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLDeviceTable *devices = container->deviceTable();
    for (int i = 0; i < devices->count(); i++) {
        if (devices->at(i).state() == 0 || devices->at(i).state() == 4)
            return 1;
    }
    CSwdlStringList missing;
    CSwdlStringList checked;
    CASWDLModuleTable *modules = container->metaInfo()->modules();
    for (int i = 0; i < modules->count(); i++) {
        const CHBString &device = modules->at(i).m_device;
        if (checked.indexOf(device) == -1) {
            for (int j = i; j < modules->count(); j++) {
                const CASWDLModuleEntry &other = modules->at(j);
                CHBString key;
                key.format(sText271, other.m_device.c_str(), other.m_module.c_str(), other.m_instance);
                if (device == other.m_device
                    && (other.m_current == other.m_target || (!other.m_version && missing.indexOf(key) == -1))) {
                    if (other.m_state == 0 || (other.m_state == 5 && !isRepairAllowed()))
                        return 1;
                    if (!other.m_version)
                        missing.append(key);
                }
            }
            checked.append(device);
        }
    }
    return 0;
}

int CSWDLDevCtrlSelection::isConfigFinalizeNecessary()
{
    CHBTrace trace(&tiSelection);
    m_domainNames.clear();
    CASWDLMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    CSwdlInputFile input;
    if (m_phase == 4) {
        for (int i = 0; i < m_domains.count(); i++) {
            CSwdlDomain &domain = m_domains[i];
            const CHBString &name = domain.m_name;
            int isUsed = metaInfo->isPacketUsed(m_domains[i].m_packet);
            if (trace.isEnabled(64))
                trace.debug(sIsConfigFinalizeNecessary, domain.m_name.c_str(), isUsed, m_phase);
            if (domain.m_name.length() && isUsed && m_domainNames.indexOf(name) == -1) {
                if (trace.isEnabled(64))
                    trace.debug(sIsConfigFinalizeNecessaryAdd, m_domains[i].m_name.c_str());
                m_domainNames.append(m_domains[i].m_name);
            }
        }
        if (m_domains.count() == 0)
            trace.info(sIsConfigFinalizeNecessaryNoPackets);
    }
    return m_domainNames.count() > 0;
}

int CSWDLDevCtrlSelection::collectDomains()
{
    CHBTrace trace(&tiSelection);
    m_domainNames.clear();
    CASWDLMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    if (trace.isEnabled(64))
        trace.debug(sIsConfigPrepareNecessary, m_domains.count());
    for (int i = 0; i < m_domains.count(); i++) {
        CSwdlDomain &domain = m_domains[i];
        const CHBString &name = domain.m_name;
        if (trace.isEnabled(64))
            trace.debug(sIsConfigPrepareNecessary1, name.isEmpty(),
                        isPrepareNecessary(metaInfo, i), m_domainNames.indexOf(name),
                        m_domainMap.indexOf(name), m_domains[i].m_packet.c_str());
        if (name.length() && isPrepareNecessary(metaInfo, i) && m_domainNames.indexOf(name) == -1
            && m_domainMap.indexOf(name) != -1) {
            if (trace.isEnabled(64))
                trace.debug(sIsConfigPrepareNecessaryWillCall, m_domains[i].m_name.c_str());
            m_domainNames.append(m_domains[i].m_name);
        }
    }
    return m_domainNames.count() > 0;
}

void CSWDLDevCtrlSelection::requestPrepared(const CHBString &domain, const int &result)
{
    CHBTrace trace(&tiSelection);
    int ignored = 0;
    const CHBString &preparedDomain = CSPSwdlClientClient::preparedDomain();
    if (m_domainIndex <= 0 || m_domainIndex - 1 >= m_domainNames.count() || m_domainNames[m_domainIndex - 1] != domain
        || CSPSwdlClientClient::prepareState() != 2 || preparedDomain != domain)
        ignored = 1;
    if (trace.isEnabled(64))
        trace.debug(sRequestPreparedFor, ignored ? sIGNORED : sText0,
                    domain.c_str(), result ? sOK : sFailed, m_domainIndex,
                    m_domainNames[m_domainIndex - 1].c_str(), CSPSwdlClientClient::prepareState() == 2,
                    preparedDomain.c_str());
    if (!ignored) {
        if (!result)
            m_734 = 1;
        if (!prepareNextDomain()) {
            if (!m_75c) {
                beginDownload();
            } else {
                if (hasFailed(savePersistentInfo(updateFile(), 0))) {
                    trace.error(sStartDownloadErrorSavingPersistentUpdateInfo);
                    createHmiEvent(CSwdlHmiEventData(6, 0, 9, 0, sText0, 0, 0))->send();
                } else {
                    prepareDownload();
                }
            }
        }
    }
}

int CSWDLDevCtrlSelection::startConfigCheck()
{
    CHBTrace trace(&tiSelection);
    m_checkTime = 0;
    if (m_domainIndex < m_domainNames.count()) {
        CSwdlDomainVersions versions;
        versions.m_domain = m_domainNames[m_domainIndex];
        collectComponents(versions);
        if (m_domainMap.indexOf(versions.m_domain) != -1) {
            if (trace.isEnabled(64))
                trace.debug(sSetCheckForStart, versions.m_domain.c_str());
            for (int i = 0; i < versions.m_versions.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sSetCheckPacketConfig, versions.m_components[i].c_str(),
                                versions.m_versions[i].c_str());
            }
            trace.info(sSetCheckEnd);
            CSPSwdlClientClient::requestCheck(versions);
            unsigned time = versions.m_versions.count() * 75000;
            if ((m_checkTimer.isActive() && time > m_checkTime) || !m_checkTimer.isActive()) {
                trace.info(sSWDLConfigAgentStartTimercheck, time);
                m_checkTime = time;
                m_checkTimer.start(time, 1);
            }
        } else {
            CASWDownloadCtrlDataContainer::instance()->metaInfo()->setUnavailable(versions.m_domain, 10);
            if (trace.isEnabled(64))
                trace.debug(sSetCheckToEmptyComponentNotRegistered, versions.m_domain.c_str());
            CSwdlDomainVersions none;
            CSPSwdlClientClient::requestCheck(none);
            m_domainIndex++;
            return startConfigCheck();
        }
        m_domainIndex++;
        return 1;
    }
    trace.info(sSetCheckToEmpty);
    CSwdlDomainVersions none;
    CSPSwdlClientClient::requestCheck(none);
    return 0;
}

void CSWDLDevCtrlSelection::resumeDownload()
{
    CHBTrace trace(&tiSelection);
    trace.info(sResumeDownloadPhase, m_phase);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (m_phase != 4) {
        if (trace.isEnabled(64))
            trace.debug(sMediaID, container->mediumId(), container->insertedMediumId(),
                        container->mediumNumber(), container->insertedMediumNumber(), container->mediumCount());
        if (container->mediumId() != container->insertedMediumId()
            || container->mediumNumber() != container->insertedMediumNumber()) {
            reportWrongMedium();
        } else if (m_hasFocus && !isLocked) {
            if (CSPHSwdlSelectionStub::mode() == 2 && CSPHSwdlSelectionStub::isUserSwdl()) {
                container->continueDownload();
                container->metaInfo()->start();
            } else {
                onDomainsFinalized();
            }
        } else {
            m_focusTimer.start(15000, 1);
        }
    } else {
        m_domains = CASWDownloadCtrlDataContainer::instance()->metaInfo()->domains(0);
        if (isConfigFinalizeNecessary()) {
            m_domainIndex = 0;
            if (!startDependingDomains())
                prepareDomains();
            else
                m_domainTimer.start(15000, 1);
        } else {
            onDomainsFinalized();
        }
    }
}

void CSWDLDevCtrlSelection::setErrorNotification(int enabled)
{
    CHBTrace trace(&tiSelection);
    if (enabled) {
        trace.info(sCSWDLDevCtrlSelectionSetNotificationToErrorM);
        CSwdlIntList errors;
        errors.append(76);
        errors.append(4);
        errors.append(234);
        errors.append(235);
        errors.append(236);
        errors.append(237);
        errors.append(238);
        errors.append(239);
        errors.append(240);
        errors.append(241);
        errors.append(242);
        errors.append(243);
        errors.append(244);
        errors.append(245);
        errors.append(246);
        m_errorMemory->subscribe(errors, sSoftwareDownloadSelection);
    } else {
        trace.info(sCSWDLDevCtrlSelectionKillNotificationToError);
        m_errorMemory->unsubscribe(sSoftwareDownloadSelection);
    }
}

int CSWDLDevCtrlSelection::useHighestSubdirectory()
{
    CHBTrace trace(&tiSelection);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->setUserSwdl(1);
    CSwdlInputFile directory;
    directory.openDirectory(container->mediumPath());
    CSwdlString name;
    CSwdlString type;
    m_userSwdlMedium = 0;
    while (directory.readDirectory(name, type)) {
        if (type == sDIR) {
            unsigned number = 0;
            if (sscanf(name.c_str(), sUnsigned, &number) == 1 && number > m_userSwdlMedium) {
                CSwdlString text;
                text.append(number);
                if (text == name)
                    m_userSwdlMedium = number;
            }
        }
    }
    if (m_userSwdlMedium) {
        trace.info(sUseHighestSubdir, m_userSwdlMedium);
        m_75c = 1;
        m_reader.setMode(m_userSwdlMedium);
        readMetaInfo();
        return 1;
    }
    trace.info(sNoHighestSubdirFound);
    return 0;
}
