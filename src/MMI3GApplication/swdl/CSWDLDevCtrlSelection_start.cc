/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN17CSwdlFileLineListC1Eii=0x0860f394 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN17CSwdlHmiEventDataC1EiPK15CSwdlStringListiRK9CHBStringS5_ii=0x0863a360 _ZN17CSwdlHmiEventDataD1Ev=0x0863a324 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"
#include "CSwdlHmiEvent.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sText9c3[] __asm__("s_095a627c");
extern const char sIGNORE[] __asm__("s_095a62a0");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sDefault[] __asm__("s_095a62a8");
extern const char sTextf23[] __asm__("s_095a62b0");
extern const char sDir[] __asm__("s_095a62e4");
extern const char sFile[] __asm__("s_095a62e8");
extern const char sTODO[] __asm__("s_095a62f0");
extern const char sDONE[] __asm__("s_095a62f8");
extern const char sNO[] __asm__("s_095a6300");
extern const char sIsSelectedForUpdate[] __asm__("s_095a6304");
extern const char sApplication[] __asm__("s_095a632c");
extern const char sBootloader[] __asm__("s_095a6338");
extern const char sCloseEquals[] __asm__("s_095a63c4");
extern const char sTODO2[] __asm__("s_095a5ee4");
extern const char sDONE2[] __asm__("s_095a63c8");
extern const char sNO2[] __asm__("s_095a63d0");
extern const char sSkipMetaCRC[] __asm__("s_095a6d70");
extern const char sMetafileCRCSkip[] __asm__("s_095a6d7c");
extern const char sMetafileCRC[] __asm__("s_095a5fd8");
extern const char sCommon[] __asm__("s_095a5bd0");
extern const char sMetafilechecksum[] __asm__("s_095a5fe8");
extern const char sNewline[] __asm__("s_095a61ac");
extern const char sUserSwdlTrue[] __asm__("s_095a6d90");
extern const char sAssemblyID[] __asm__("s_095a6008");
extern const char sReleaseName[] __asm__("s_095a63f8");
extern const char sUseDSIv2True[] __asm__("s_095a6da4");
extern const char sMediumCriticalEventOccuredTrue[] __asm__("s_095a6414");
extern const char sColon[] __asm__("s_095a65d0");
extern const char sUnsigned[] __asm__("s_095a5d00");
extern const char sOpen[] __asm__("s_095a602c");
extern const char sBackslash[] __asm__("s_095a5a88");
extern const char sIGNORE0Default0[] __asm__("s_095a6db8");
extern const char sTODO3[] __asm__("s_095a6dd4");
extern const char sDONE3[] __asm__("s_095a6ddc");
extern const char sFinalizeTargets[] __asm__("s_095a65ac");
extern const char sUseFinalizeTargets[] __asm__("s_095a65bc");
extern const char sSWDLCannotBeStartedAsAFinalizeTargetIsNeeded[] __asm__("s_095a6ec8");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sHBpersistenceSWDLLog[] __asm__("s_095a6f0c");
extern const char sHBpersistenceSWDLLogUser[] __asm__("s_095a6f24");
extern const char sRequestStartDownloadTestMediaDetectorIsActiv[] __asm__("s_095a6f44");
extern const char sRequestStartDownloadWrongPhase[] __asm__("s_095a6f78");
extern const char sRelease[] __asm__("s_095a5c4c");
extern const char sCommonRelease[] __asm__("s_095a7060");
extern const char sClose[] __asm__("s_095a6030");
extern const char sName[] __asm__("s_095a7070");
extern const char sPath[] __asm__("s_095a7078");
extern const char sReleaseInfoIsIncompletePathWasNotFoundFor[] __asm__("s_095a7080");
extern const char sPath2[] __asm__("s_095a70b8");
extern const char sParsedMetainfoPhaseBolomodeMaxParallelSubDir[] __asm__("s_095a70c0");
extern const char sUseSubDirs[] __asm__("s_095a7108");
extern const char sChangedPhase[] __asm__("s_095a7114");
extern const char sBootloaderIsNotRunningInPhase3[] __asm__("s_095a7128");
extern const char sDONE4[] __asm__("s_095a71ac");
extern const char sWriteFileFailed[] __asm__("s_095a71b4");

extern "C" int sscanf(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");

extern int isMediaDetectorTest __asm__("d_09a38444");

int CSWDLDevCtrlSelection::selectDevice(const CHBString &line)
{
    CHBTrace trace(&tiSelection);
    char device[32];
    char module[32];
    char language[32];
    char type[32];
    char release[32];
    char state[32];
    unsigned instance;
    unsigned moduleInstance = 0;
    unsigned first = 0;
    unsigned second = 0;
    release[0] = 0;
    state[0] = 0;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (sscanf(line.c_str(), sText9c3, device, &instance, state, &first, release,
               &second) == 6) {
        if (compareText(state, sIGNORE))
            hbAssert(3570, sCSWDLDevCtrlSelectionCpp);
        if (first)
            hbAssert(3571, sCSWDLDevCtrlSelectionCpp);
        if (second)
            hbAssert(3572, sCSWDLDevCtrlSelectionCpp);
        if (compareText(release, sDefault))
            hbAssert(3573, sCSWDLDevCtrlSelectionCpp);
        container->ignoreDevice(device, instance);
        return 1;
    }
    sscanf(line.c_str(), sTextf23, device, &instance, module,
           &moduleInstance, language, type, state, &first, release, &second);
    if (!compareText(type, sDir) || !compareText(type, sFile))
        return 1;
    if (m_phase == 2 || m_phase == 3) {
        int number = mediumNumber(device, module);
        if (number != container->mediumNumber())
            return 1;
    }
    CASWDLDeviceTable *devices = container->deviceTable();
    for (int i = 0; i < devices->count(); i++) {
        CASWDLDeviceEntry &entry = devices->at(i);
        CASWDLModuleInfoList &modules = entry.modules();
        CHBString entryLanguage(languageName(entry.language()));
        if ((entry.name() == device && entry.instance() == instance
             && (entryLanguage == language || entryLanguage == release)) != 0) {
            for (int j = 0; j < modules.count(); j++) {
                CASWDLModuleInfo &info = modules.at(j);
                if ((info.name() == module && info.m_instance == moduleInstance) != 0) {
                    if (release[0])
                        entry.setRelease(container->releaseIndex(release));
                    if (compareText(state, sTODO) && compareText(state, sDONE) && compareText(state, sNO))
                        hbAssert(3634, sCSWDLDevCtrlSelectionCpp);
                    int isFinished = compareText(state, sTODO) != 0;
                    if (!isFinished && trace.isEnabled(64))
                        trace.debug(sIsSelectedForUpdate, device, module, moduleInstance,
                                    entryLanguage.c_str(), instance);
                    if (!compareText(type, sApplication)
                        || (compareText(type, sBootloader) && (hbAssert(3647, sCSWDLDevCtrlSelectionCpp), 0)))
                        entry.selectApplication(j, isFinished);
                    else
                        entry.selectBootloader(j, isFinished);
                    entry.setSelected(1);
                    return 1;
                }
            }
        }
    }
    return 0;
}

void CSWDLDevCtrlSelection::markDevicesDone()
{
    CSwdlStringList lines;
    CHBString pattern;
    if (m_phase == 4)
        pattern = sCloseEquals;
    else
        pattern = sTODO2;
    for (unsigned short i = 0; i < m_updateLines.count(); i++) {
        CHBString &line = m_updateLines[i];
        if (line.at(0) == '[') {
            CHBStringIterator it = line.find(sTODO2);
            if (line.end() == it)
                it = line.find(sDONE2);
            if (line.end() == it)
                it = line.find(sNO2);
            if (it != line.end()) {
                CHBString name = line.left(it);
                CHBString device = name.mid(name.length() - 1);
                if (isDeviceName(device)) {
                    lines.append(line);
                    continue;
                }
            }
            it = line.find(pattern);
            if (it != line.end())
                selectDevice(line);
        }
    }
    CASWDownloadCtrlDataContainer::instance()->metaInfo()->setSelectedDevices(lines);
}

int CSWDLDevCtrlSelection::savePersistentInfo(const CSwdlString &file, int userSwdl)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlFileLineList lines(1, 1);
    if (container->metaInfoFile()->hasKey(sSkipMetaCRC)) {
        lines.append(sMetafileCRCSkip);
    } else {
        CSwdlString crc;
        crc.append(sMetafileCRC)
            .append(container->metaInfoFile()->value(sCommon, sMetafilechecksum))
            .append(sNewline);
        lines.append(crc);
    }
    CSwdlString userSwdlLine(sUserSwdlTrue);
    CSwdlString assemblyId(sAssemblyID);
    CSwdlString releaseName(sReleaseName);
    releaseName += container->releaseName() + sNewline;
    unsigned mediumId = container->insertedMediumId();
    assemblyId.setFormat(0).append(mediumId).append(sNewline);
    lines.append(sUseDSIv2True);
    lines.append(assemblyId);
    lines.append(releaseName);
    if (container->hasCriticalEvent())
        lines.append(sMediumCriticalEventOccuredTrue);
    if (container->isUserSwdl())
        lines.append(userSwdlLine);
    container->logAbort(m_75c, m_reader.userSwdlId(), !m_760);
    container->openLog((m_phase == 1 && !m_760) || !m_75c);
    container->logStart();
    container->logDevices();
    CASWDLDeviceTable *devices = container->deviceTable();
    if (m_reader.exportTo(lines, m_75c, m_760 ? m_760 : m_userSwdlMedium, m_userSwdlMedium)) {
    collectBoloDevices(lines);
    devices->exportLines(lines, m_updateLines);
    container->metaInfo()->exportLines(lines, m_updateLines);
    collectOtherDevices(lines);
    container->storeSettings();
    CSwdlFileLineList boloDevices = container->boloDevices();
    int hasBoloDevices = boloDevices.count() > 0;
    if ((m_75c || m_phase == 4) && m_ignoredDevices.count() > 0 && !hasBoloDevices) {
        for (int i = 0; i < m_ignoredDevices.count(); i++) {
            CSwdlString &entry = m_ignoredDevices.at(i);
            int pos = entry.indexOf(sColon);
            if (pos <= 0)
                hbAssert(4823, sCSWDLDevCtrlSelectionCpp);
            CSwdlString device = entry.mid(0, pos);
            unsigned instance = 0;
            sscanf(entry.mid(pos + 1).c_str(), sUnsigned, &instance);
            CSwdlString line;
            line.append(sOpen).append(device).append(sBackslash).append(instance).append(sIGNORE0Default0);
            lines.append(line);
        }
    }
    if (userSwdl) {
        for (int i = 0; i < lines.count(); i++)
            lines.at(i) = lines.at(i).replaced(sTODO3, sDONE3);
    }
    if (!writeFile(lines, file))
        return 0;
    } else {
        return 0;
    }
    return 1;
}

void CSWDLDevCtrlSelection::requestStartDownload()
{
    CHBTrace trace(&tiSelection);
    CSPHSwdlSelectionStub::acceptStart();
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CASWDLIniFile *file = container->metaInfoFile();
    if (((file->hasKey(sFinalizeTargets) || file->hasKey(sUseFinalizeTargets)) && !container->updateMedium()) != 0) {
        trace.error(sSWDLCannotBeStartedAsAFinalizeTargetIsNeeded);
        createHmiEvent(CSwdlHmiEventData(6, 0, 9, 0, sText0, 0, 0))->send();
        return;
    }
    createDirectory(sHBpersistenceSWDLLog, 0);
    createDirectory(sHBpersistenceSWDLLogUser, 1);
    if (isMediaDetectorTest) {
        trace.error(sRequestStartDownloadTestMediaDetectorIsActiv);
        createHmiEvent(CSwdlHmiEventData(6, 0, 9, 0, sText0, 0, 0))->send();
        return;
    }
    if ((m_phase != 1 && m_phase != 4) != 0) {
        trace.error(sRequestStartDownloadWrongPhase, m_phase);
        return;
    }
    checkFlashWritable();
    CSwdlOutputFile file2;
    file2.remove(userUpdateFile());
    if (m_phase == 4) {
        CSwdlInputFile input;
        container->logAbort(m_75c, m_reader.userSwdlId(), input.exists(userUpdateFile(), 0) ^ 1);
        container->writeLog();
        container->closeLog();
        container->removeOldLogs();
    }
    container->updateStarted();
    createHmiEvent(CSwdlHmiEventData(1, 0, 0, sText0, sText0, 0, 0))->send();
    if (container->isUserSwdl())
        container->variant()->setUserSwdlActive(1);
    if (m_phase == 1)
        m_limitedLifetime->requestStart();
    else
        onStartAllowed(1);
}

void CSWDLDevCtrlSelection::reportReleases()
{
    CHBTrace trace(&tiSelection);
    if (!m_isNewDsi)
        return;
    CSwdlStringList names;
    m_mediumPaths.clear();
    CASWDLIniFile *file = CASWDownloadCtrlDataContainer::instance()->metaInfoFile();
    CSwdlString release = file->value(sCommon, sRelease);
    CSwdlString section(sCommon);
    if (release.isEmpty()) {
        unsigned number = 1;
        CSwdlString name;
        do {
            section = sOpen;
            section.append(sCommonRelease).append(number).append(sClose);
            number++;
            name = file->value(section, sName);
            if (!name.isEmpty()) {
                CSwdlString path = file->value(section, sPath);
                if (path.isEmpty()) {
                    trace.error(sReleaseInfoIsIncompletePathWasNotFoundFor, section.c_str());
                    if (m_phase == 1)
                        CSPHSwdlSelectionStub::reportMedium(4, (section + sPath2).string(), names);
                    else
                        showPopup(10, 4, (section + sPath2).string());
                    return;
                }
                if (!isVariantMissing(section) && !isRegionMissing(section)) {
                    names.append(name.string());
                    m_mediumPaths.append(path.string());
                }
            }
        } while (!name.isEmpty());
        m_mediumPaths.squeeze();
    } else if (!isVariantMissing(section) && !isRegionMissing(section)) {
        names.append(release.string());
        m_mediumPaths.append(sText0);
    }
    CSPHSwdlSelectionStub::reportMedium(1, sText0, names);
}

void CSWDLDevCtrlSelection::onMetaInfoParsed()
{
    CHBTrace trace(&tiSelection);
    if (!m_isNewDsi)
        return;
    if (m_760) {
        requestStartUserSwdl();
        return;
    }
    if (m_diagnosis)
        m_diagnosis->start(m_phase == 2, m_updateLines);
    m_retries = 0;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (trace.isEnabled(64))
        trace.debug(sParsedMetainfoPhaseBolomodeMaxParallelSubDir, m_phase,
                    container->isBoloModeActive(), container->maxParallelDownloads(), m_75c);
    if ((m_phase == 1 && !m_75c && container->metaInfoFile()->hasKey(sUseSubDirs) && useHighestSubdirectory()) != 0)
        return;
    if (m_phase == 2) {
        int phase = updatePhase(0);
        m_phase = phase;
        container->setPhase(phase);
        trace.info(sChangedPhase, m_phase);
    }
    applyDiagnosisSettings();
    CHBString medium;
    if (m_phase > 1 && !isMetaInfoValid(medium)) {
        reportWrongMedium();
        m_744 = 0;
        return;
    }
    m_744 = 0;
    if (m_phase == 1) {
        if (m_624) {
            reportReleases();
        } else {
            if (m_75c)
                container->selectRelease(container->selectedRelease());
            selectUserSwdl();
        }
    } else if (m_phase > 1) {
        CASWDownloadCtrlDataContainer::instance()->metaInfo()->setPrepared(0);
        CASWDLDirectory *directory = container->directory();
        directory->setLines(m_updateLines);
        if (m_phase == 3 && !container->isBoloModeActive()) {
            showRebootScreen();
            trace.error(sBootloaderIsNotRunningInPhase3);
            m_rebooting = 3;
            m_popupTimer.start(5000, 1);
            return;
        }
        readStartMedium();
        markDevicesDone();
        if (m_phase == 4) {
            CASWDLDeviceTable *devices = container->deviceTable();
            for (short i = 0; i < devices->count(); i++)
                directory->prepareDevice(container, devices, devices->at(i).name(), 0);
            storeMetaInfo();
        }
        reportDiagnosis(1);
    }
}

void CSWDLDevCtrlSelection::setCopyState(int second, int third, const CHBString &file, unsigned char instance,
                                         const CHBString &count)
{
    CHBTrace trace(&tiSelection);
    removeUpdateFiles();
    CSwdlFileLineList lines(1, 1);
    unsigned short i;
    for (i = 0; i < m_updateLines.count(); i++) {
        CHBString &line = m_updateLines[i];
        int isUnchanged = 1;
        if (line.at(0) == '[') {
            CHBStringIterator it = line.find(sTODO2);
            if (it != line.end()) {
                CHBString name = line.left(it);
                CHBString device = name.mid(name.length() - 1);
                if (((second && !isThirdPhaseDevice(device, m_updateLines))
                     || (third && isThirdPhaseDevice(device, m_updateLines)))
                    && isCopyFinished(device, file, instance, count) && isMediumUsed(device)) {
                    isUnchanged = 0;
                    CSwdlString text;
                    text.append(sOpen)
                        .append(device)
                        .append(sDONE4)
                        .append(line.mid(line.length() - device.length() - 7))
                        .append(sNewline);
                    lines.append(text);
                }
            }
        }
        if (isUnchanged) {
            CSwdlString text;
            text.append(m_updateLines[i]).append(sNewline);
            lines.append(text);
        }
    }
    m_updateLines.clear();
    for (i = 0; i < lines.count(); i++) {
        CSwdlString line = lines.at(i);
        if (line.startsWith(sNewline))
            line = line.mid(0, line.length() - 1);
        m_updateLines.append(line.string());
    }
    if (hasFailed(writeFile(lines, updateFile()))) {
        trace.error(sWriteFileFailed);
        createHmiEvent(CSwdlHmiEventData(6, 0, 9, 0, sText0, 0, 0))->send();
    }
}
