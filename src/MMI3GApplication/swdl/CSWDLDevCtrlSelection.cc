/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN14CSwdlFlashInfoC1Ev=0x086abc90 _ZN14CSwdlFlashInfoD1Ev=0x086abbf0 _ZN17CSwdlFileLineListC1Eii=0x0860f394 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 _ZN17CSwdlUnsignedListC1Ev=0x08099b5c _ZN17CSwdlUnsignedListD1Ev=0x080728e0 system=0x085d08d4 open=0x086e86f4 close=0x086e8aac __get_errno_ptr=0x0804acc0 _ZN13CASWDLVersionC1Eiii=0x08640ef0 _ZN9CSwdlLockC1Eiiii=0x086e2e40 _ZN9CSwdlLockD1Ev=0x086e3144 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"
#include "CSwdlFlashInfo.h"
#include "CSwdlHmiEvent.h"

extern const CHBTraceInfo tiCheckFlash __asm__("d_09ce312c");
extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sRequestSetVersionV[] __asm__("s_095a792c");
extern const char sRequestSetVersionComponentNameMustNotBeEmpty[] __asm__("s_095a7954");
extern const char sColon[] __asm__("s_095a65d0");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sVariant[] __asm__("s_095a7030");
extern const char sMMI3G[] __asm__("s_095a7038");
extern const char sSkipCheckSignatureAndVariant[] __asm__("s_095a7040");
extern const char sSkipCheckRegion[] __asm__("s_095a7018");
extern const char sRegion[] __asm__("s_095a7028");
extern const char sRequestStartDownloadLimitedLifetimeDidnTAllo[] __asm__("s_095a6e88");
extern const char sCheckStartedDomainsIsNotRegisteredYet[] __asm__("s_095a69fc");
extern const char sCheckStartedDomainsIsRegistered[] __asm__("s_095a6a2c");
extern const char sSetPrepareFor[] __asm__("s_095a68fc");
extern const char sSetPrepareToEmpty[] __asm__("s_095a6914");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sReadingMetainfoIsNotTriggeredAsARebootIntoBo[] __asm__("s_095a6788");
extern const char sWeCannotDisplayAPopupAsWeGotNoFocusWeRetryIn[] __asm__("s_095a65e4");
extern const char sWrongMedia[] __asm__("s_095a65d4");
extern const char sFinalizeTargets[] __asm__("s_095a65ac");
extern const char sUseFinalizeTargets[] __asm__("s_095a65bc");
extern const char sHBpersistenceSWDLCheckFfsWriteableAlwaysTxt[] __asm__("s_095a5d08");
extern const char sHBpersistenceSWDLCheckEfsTxt[] __asm__("s_095a5d38");
extern const char sOpeningFailedWeAssumeProductionModeAndRemoun[] __asm__("s_095a5d5c");
extern const char sMountEfsRwSh[] __asm__("s_095a5da8");

extern "C" int system(const char *command);
extern "C" int open(const char *path, int flags, int mode);
extern "C" int close(int fd);
extern "C" int *__get_errno_ptr();

extern int flashChecked __asm__("d_09a3842c");
extern int consistencyChecked __asm__("d_09a38420");

class CSwdlLock {
public:
    CSwdlLock(int, int, int, int);
    ~CSwdlLock();
    int tryLock() __asm__("FUN_086e2f7c");

private:
    int m_0[5];
};

void CSWDLDevCtrlSelection::requestSetVersion(const CHBString &name, const int &major, const int &minor,
                                              const int &patch)
{
    CHBTrace trace(&tiSelection);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetVersionV, name.c_str(), major, minor, patch);
    if (name.length() != 0) {
        CASWDownloadCtrlDataContainer::instance()->versions()->setVersion(name, CASWDLVersion(major, minor, patch));
        setDomainVersion(name, CASWDLVersion(major, minor, patch));
        if (m_domainTimer.isActive() && areDomainsStarted()) {
            m_domainTimer.stop();
            prepareDomains();
        }
    } else {
        trace.error(sRequestSetVersionComponentNameMustNotBeEmpty);
    }
}

void CSWDLDevCtrlSelection::reportCopyProgress(const CHBString &text)
{
    CSwdlLock lock(0, 0, 0, 0);
    if (lock.tryLock()) {
        CHBStringIterator separator = text.find(sColon);
        if ((separator != text.end()) != 1)
            hbAssert(5341, sCSWDLDevCtrlSelectionCpp);
        CHBString file = text.left(separator);
        CHBString count = text.mid(text.length() - file.length() - 1);
        if (m_phase != 2)
            hbAssert(5345, sCSWDLDevCtrlSelectionCpp);
        setCopyState(1, 0, file, 0, count);
    }
}

void CSWDLDevCtrlSelection::requestStartUpdate()
{
    if (m_phase > 1) {
        CSPHSwdlSelectionStub::acceptStartDownload();
        CSPSwdlConfigClient::requestConfiguration();
        m_selections = 0;
        checkConnections();
        m_selections++;
        m_popupTimer.start(1000, 1);
        CSPSwdlPresCtrlClient::setState(4, 0);
        CSPSwdlPresCtrlClient::setCancelable(1);
        if (m_phase < 4)
            CSPSwdlPresCtrlClient::setActive(1);
        else
            CSPSwdlPresCtrlClient::setActive(0);
    } else {
        CSPSwdlPresCtrlClient::setState(1, 0);
        CSPSwdlPresCtrlClient::setCancelable(0);
        CSPSwdlPresCtrlClient::setActive(0);
    }
}

static inline int hasMetaInfoKey(CASWDownloadCtrlDataContainer *container, const char *key)
{
    return container->metaInfoFile()->hasKey(key);
}

static inline int hasMetaInfoValue(CASWDownloadCtrlDataContainer *container, const CSwdlString &section,
                                   const char *key, const char *value)
{
    return container->metaInfoFile()->value(section, key) == value;
}

int CSWDLDevCtrlSelection::isVariantMissing(const CSwdlString &section)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (hasMetaInfoValue(container, section, sVariant, sMMI3G) || container->variant()->isUnrestricted()
        || hasMetaInfoKey(container, sSkipCheckSignatureAndVariant))
        return 0;
    return isValueMissing(section, sVariant, CASWDownloadCtrlDataContainer::instance()->variantName());
}

int CSWDLDevCtrlSelection::isRegionMissing(const CSwdlString &section)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (container->variant()->isUnrestricted() || hasMetaInfoKey(container, sSkipCheckRegion))
        return 0;
    return isValueMissing(section, sRegion, CASWDownloadCtrlDataContainer::instance()->regionName());
}

int CSWDLDevCtrlSelection::isValueMissing(const CSwdlString &section, const CSwdlString &key,
                                          const CSwdlString &value)
{
    CSwdlFileLineList values(1, 1);
    unsigned char number = 1;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlString entry;
    do {
        CSwdlString name(key);
        if (number > 1)
            name.append(number);
        number++;
        entry = container->metaInfoFile()->value(section, name);
        if (entry.length()) {
            entry = entry.toUpper();
            values.append(entry);
        }
    } while (entry.length());
    return values.indexOf(value.toUpper()) == -1;
}

void CSWDLDevCtrlSelection::onStartAllowed(int allowed)
{
    CHBTrace trace(&tiSelection);
    if (!allowed) {
        trace.error(sRequestStartDownloadLimitedLifetimeDidnTAllo);
        return;
    }
    CASWDownloadCtrlDataContainer::instance()->startDownload();
    CSPSwdlPresCtrlClient::setState(3, 0);
    CSPSwdlPresCtrlClient::setCancelable(1);
    CSPSwdlPresCtrlClient::setActive(1);
    if (!m_75c && collectDomains()) {
        m_domainIndex = 0;
        m_734 = 0;
        prepareNextDomain();
    } else {
        beginDownload();
    }
}

int CSWDLDevCtrlSelection::areDomainsStarted()
{
    CHBTrace trace(&tiSelection);
    int started = 1;
    for (int i = 0; i < m_domains.count(); i++) {
        if (m_domainMap.indexOf(m_domains[i].m_name) == -1) {
            if (trace.isEnabled(64))
                trace.debug(sCheckStartedDomainsIsNotRegisteredYet, m_domains[i].m_name.c_str());
            started = 0;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(sCheckStartedDomainsIsRegistered, m_domains[i].m_name.c_str());
    }
    return started;
}

int CSWDLDevCtrlSelection::prepareNextDomain()
{
    CHBTrace trace(&tiSelection);
    if (m_domainIndex < m_domainNames.count()) {
        if (trace.isEnabled(64))
            trace.debug(sSetPrepareFor, m_domainNames[m_domainIndex].c_str());
        const CHBString &domain = m_domainNames[m_domainIndex];
        if (m_domainMap.indexOf(domain) == -1)
            hbAssert(4239, sCSWDLDevCtrlSelectionCpp);
        const CHBString &name = m_domainNames[m_domainIndex];
        CSPSwdlClientClient::requestPrepare(name);
        m_domainIndex++;
        return 1;
    }
    trace.info(sSetPrepareToEmpty);
    CSPSwdlClientClient::requestPrepare(sText0);
    return 0;
}

void CSWDLDevCtrlSelection::requestSelectMedium(const int &medium)
{
    CSPHSwdlSelectionStub::acceptSelectMedium();
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->setUpdatePath(sText0);
    container->setUpdateMedium(0);
    m_760 = 0;
    m_624 = 0;
    m_75c = 0;
    container->setUserSwdl(0);
    setMediumPath(m_mediumPaths[medium]);
    readMetaInfo();
}

void CSWDLDevCtrlSelection::retryReadMetaInfo(int ready)
{
    if (ready) {
        m_retries = 0;
        if (m_phase > 1 && !m_744) {
            m_reader.setPath(sText0);
            m_reader.setMode(0);
        }
        readMetaInfo();
    } else {
        onMetaInfo(0);
    }
}

void CSWDLDevCtrlSelection::readMetaInfo()
{
    CHBTrace trace(&tiSelection);
    if (!m_boloRequested) {
        checkFlashWritable();
        if (!CASWDownloadCtrlDataContainer::instance()->startReadMetaInfo())
            onMetaInfo(0);
    } else {
        trace.info(sReadingMetainfoIsNotTriggeredAsARebootIntoBo);
    }
}

void CSWDLDevCtrlSelection::showPopup(int popup, int argument, const CHBString &text)
{
    CHBTrace trace(&tiSelection);
    if (m_hasFocus) {
        m_popup = 0;
        m_popupArgument = 0;
        m_popupText = sText0;
        CHBString devices;
        if (popup == 5)
            devices = deviceText(m_missingDevices);
        createHmiEvent(CSwdlHmiEventData(6, 0, popup, sText0, devices, 0, 0))->send();
    } else {
        trace.warning(sWeCannotDisplayAPopupAsWeGotNoFocusWeRetryIn);
        m_popup = popup;
        m_popupArgument = argument;
        m_popupText = text;
        m_popupTimer.start(1000, 1);
    }
}

void CSWDLDevCtrlSelection::reportWrongMedium()
{
    CHBTrace trace(&tiSelection);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlString text = container->mediumName();
    text.append(sColon).setFormat(0).append(container->mediumId());
    if (trace.isEnabled(64))
        trace.debug(sWrongMedia, text.c_str());
    createHmiEvent(CSwdlHmiEventData(6, 0, 7, text.string(), sText0, container->mediumNumber(), container->mediumCount()))
        ->send();
}

void CSWDLDevCtrlSelection::requestGetMedia()
{
    CSPHSwdlSelectionStub::acceptGetMedia();
    CSwdlUnsignedList media;
    CASWDLIniFile *file = CASWDownloadCtrlDataContainer::instance()->metaInfoFile();
    int useTargets = file->hasKey(sFinalizeTargets) || file->hasKey(sUseFinalizeTargets);
    if (useTargets) {
        media.append(4);
        media.append(5);
        unsigned target = m_reader.target();
        if (media.indexOf(unsigned(target)) == -1)
            media.append(unsigned(target));
    }
    CSPHSwdlSelectionStub::responseGetMedia(media);
}

void CSWDLDevCtrlSelection::collectComponents(CSwdlDomainVersions &versions)
{
    for (int i = 0; i < m_domains.count(); i++) {
        if (m_domains[i].m_name == versions.m_domain && m_domains[i].m_component.length()) {
            versions.m_components.append(m_domains[i].m_component);
            versions.m_versions.append(m_domains[i].m_version);
        }
    }
}

void CSWDLDevCtrlSelection::collectUsedComponents(CSwdlDomainVersions &versions)
{
    CASWDLMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    for (int i = 0; i < m_domains.count(); i++) {
        if (m_domains[i].m_name == versions.m_domain && metaInfo->isPacketUsed(m_domains[i].m_packet)
            && m_domains[i].m_component.length()) {
            versions.m_components.append(m_domains[i].m_component);
            versions.m_versions.append(versionText(m_domains[i].m_target));
        }
    }
}

void CSWDLDevCtrlSelection::requestCheckConsistency()
{
    CSPHSwdlSelectionStub::acceptCheckConsistency();
    int result = 1;
    if (!consistencyChecked) {
        CSwdlFlashInfo info;
        if (hasFailed(info.verify(changedFiles())))
            result = 2;
    }
    CSPHSwdlSelectionStub::responseCheckConsistency(result);
}

void CSWDLDevCtrlSelection::checkFlashWritable()
{
    CHBTrace trace(&tiCheckFlash);
    CSwdlInputFile input;
    if (!flashChecked || input.exists(sHBpersistenceSWDLCheckFfsWriteableAlwaysTxt, 0)) {
        flashChecked = 1;
        CSwdlOutputFile file;
        CSwdlString path(sHBpersistenceSWDLCheckEfsTxt);
        file.remove(path);
        file.truncate(path);
        int fd = open(path.c_str(), 0x302, 0666);
        if (fd == -1) {
            trace.error(sOpeningFailedWeAssumeProductionModeAndRemoun, path.c_str(), fd,
                        *__get_errno_ptr());
            system(sMountEfsRwSh);
        } else {
            close(fd);
            file.remove(path);
        }
    }
}
