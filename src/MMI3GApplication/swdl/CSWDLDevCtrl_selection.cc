/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelectFile __asm__("d_09ce3228");
extern const CHBTraceInfo tiDeviceConnected __asm__("d_09ce324c");
extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");

extern const char sSlash[] __asm__("s_095a8e78");
extern const char sDONE[] __asm__("s_095a9504");
extern const char sText0[] __asm__("s_095a9218");
extern const char sOpen[] __asm__("s_095a8f74");
extern const char sTODO[] __asm__("s_095a950c");
extern const char sNewline[] __asm__("s_095a9260");
extern const char sTextd70[] __asm__("s_095a9730");
extern const char sTextc9d[] __asm__("s_095a975c");
extern const char sTODO2[] __asm__("s_095a9788");
extern const char sNO[] __asm__("s_095a9790");
extern const char sDONE2[] __asm__("s_095a9794");
extern const char sCSwdlDevCtrlCpp[] __asm__("s_095a8e20");
extern const char sIsSelectedForUpdate[] __asm__("s_095a979c");
extern const char sApplication[] __asm__("s_095a9238");
extern const char sSetSelectionForFileFailed[] __asm__("s_095a97c4");
extern const char sText85d[] __asm__("s_095a921c");
extern const char sWaitingForDevice[] __asm__("s_095a9800");
extern const char sCheckingModules[] __asm__("s_095a9820");
extern const char sIsAv[] __asm__("s_095a9844");
extern const char sNA[] __asm__("s_095a9854");
extern const char sNADevice[] __asm__("s_095a9864");
extern const char sNAInstance[] __asm__("s_095a987c");
extern const char sNALanguage[] __asm__("s_095a9890");
extern const char sIsNotConnected[] __asm__("s_095a98a8");
extern const char sNotOKPerform3FingerReset[] __asm__("s_095a99fc");
extern const char sOKPerform3FingerReset[] __asm__("s_095a9a1c");
extern const char sSummary[] __asm__("s_095a9a38");
extern const char sText50[] __asm__("s_095a9bec");
extern const char sAutomaticReboot[] __asm__("s_095a9bf0");
extern const char sPleaseWaitForReboot[] __asm__("s_095a9c04");
extern const char sAutoReboot[] __asm__("s_095a9c1c");

extern "C" int sscanf(const char *s, const char *format, ...);
int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");
int compareNoCase(const char *a, const char *b) __asm__("FUN_0804c7c4");
int compareType(const char *a, const char *b) __asm__("FUN_0804a764");

int CSWDLDevCtrl::resetDoneDevices()
{
    CSwdlOutputFile file;
    if (file.open(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName), 1)) {
        CSwdlString text;
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = m_lines[i];
            int unchanged = 1;
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sDONE));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (!isApplicationMissing(device)) {
                        unchanged = 0;
                        text = sText0;
                        text.append(sOpen).append(device).append(sTODO).append(CSwdlString(line.mid(line.length() - device.length() - 7))).append(sNewline);
                        file.write(text);
                    }
                }
            }
            if (unchanged) {
                text = sText0;
                text.append(m_lines[i]).append(sNewline);
                file.write(text);
            }
        }
        file.close();
        return 1;
    }
    return 0;
}

int CSWDLDevCtrl::setSelectionForFile(const CHBString &line)
{
    CHBTrace trace(&tiSelectFile);
    char device[32];
    char module[32];
    char language[32];
    char type[32];
    char release[32];
    char state[32];
    unsigned index = 0;
    int version = 0;
    unsigned instance;
    release[0] = 0;
    state[0] = 0;
    if (sscanf(line.c_str(), sTextd70, device, &instance, module, &index,
               language, type, state, &version, release) != 9) {
        release[0] = 0;
        sscanf(line.c_str(), sTextc9d, device, &instance, module, &index, language,
               type, state, &version);
    }
    CASWDLDeviceTable *table = dataContainer->deviceTable();
    for (int i = 0; i < table->count(); i++) {
        CASWDLDeviceEntry &entry = table->at(i);
        CASWDLModuleInfoList &modules = entry.modules();
        CHBString name(languageName(entry.language()));
        if ((entry.name() == device && entry.instance() == instance &&
             (name == CHBString(language) || name == CHBString(release))) != 0) {
            for (int j = 0; j < modules.count(); j++) {
                CASWDLModuleInfo &info = modules.at(j);
                if ((info.name() == module && info.m_instance == index) != 0) {
                    if (release[0] != 0)
                        entry.setRelease(dataContainer->releaseIndex(CSwdlString(release)));
                    int selection = 1;
                    if (compareNoCase(state, sTODO2) != 0) {
                        if (compareNoCase(state, sNO) != 0 && compareNoCase(state, sDONE2) != 0)
                            hbAssert(2746, sCSwdlDevCtrlCpp);
                    } else {
                        selection = 0;
                        if (trace.isEnabled(64))
                            trace.debug(sIsSelectedForUpdate, device, module, index, name.c_str(),
                                        instance);
                    }
                    if (compareType(type, sApplication) == 0)
                        entry.selectModule(j, selection);
                    else
                        entry.selectApplication(j, selection);
                    entry.setSelected(1);
                    return 1;
                }
            }
        }
    }
    do {
        trace.error(sSetSelectionForFileFailed, device, instance, module, index, language,
                    type, state, version, release);
    } while (0);
    return 0;
}

int CSWDLDevCtrl::isDeviceConnected(const CHBString &path)
{
    CHBTrace trace(&tiDeviceConnected);
    char device[32];
    char module[32];
    char language[32];
    char type[32];
    unsigned index = 0;
    unsigned instance;
    sscanf(path.c_str(), sText85d, device, &instance, module, &index, language, type);
    trace.info(sWaitingForDevice, device, instance, module, language);
    dataContainer->setWaitingDevice(CSwdlString(device));
    CASWDLDeviceTable *table = dataContainer->deviceTable();
    for (int i = 0; i < table->count(); i++) {
        CASWDLDeviceEntry &entry = table->at(i);
        if (trace.isEnabled(64))
            trace.debug(sCheckingModules, entry.name().c_str(), entry.instance(),
                        languageName(entry.language()), entry.modules().count());
        if ((entry.name() == device && instance == entry.instance() &&
             compareText(language, languageName(entry.language())) == 0) != 0) {
            CASWDLModuleInfoList &modules = entry.modules();
            for (int j = 0; j < modules.count(); j++) {
                CASWDLModuleInfo &info = modules.at(j);
                if (info.name() == module) {
                    if (trace.isEnabled(64))
                        trace.debug(sIsAv, entry.name().c_str(), info.name().c_str());
                    return 1;
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(sNA, entry.name().c_str(), info.name().c_str(), module);
                }
            }
        } else {
            if (entry.name() != device) {
                if (trace.isEnabled(64))
                    trace.debug(sNADevice, device, entry.name().c_str());
            }
            if (instance != entry.instance()) {
                if (trace.isEnabled(64))
                    trace.debug(sNAInstance, instance, entry.instance());
            }
            if (compareText(language, languageName(entry.language())) != 0) {
                if (trace.isEnabled(64))
                    trace.debug(sNALanguage, language, languageName(entry.language()));
            }
        }
    }
    trace.warning(sIsNotConnected, path.c_str());
    return 0;
}

void CSWDLDevCtrl::downloadFinished()
{
    if (m_phase == 2) {
        markDevicesDone();
    } else if (m_phase == 3) {
        markBoloDevicesDone(1, 0);
    } else if (m_phase == 4) {
        dataContainer->m_downloadControl.reset(1);
        CHBString result;
        if (dataContainer->directory()->isAnyVersionWrong()) {
            responseDownloadResult(1);
            result = sNotOKPerform3FingerReset;
        } else {
            responseDownloadResult(0);
            result = sOKPerform3FingerReset;
        }
        responseUpdateDlError(sSummary, 100, 255, result, 0);
        CSwdlOutputFile file;
        file.rename(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName),
                    CSwdlString(swdlDirectory + CHBString(sText50) + updateFileName));
    }
    int phase = determinePhase();
    if ((phase == 2 || phase == 4) != 0) {
        responseUpdateDlError(sAutomaticReboot, 0, 255, sPleaseWaitForReboot, 0);
        m_eraseResult = 0;
        m_eraseTimer.start(10000, 1);
    } else if (phase == 3) {
        responseUpdateDlError(sAutoReboot, 0, 255, sPleaseWaitForReboot, 0);
        m_eraseResult = 1;
        m_eraseTimer.start(10000, 1);
    }
}
