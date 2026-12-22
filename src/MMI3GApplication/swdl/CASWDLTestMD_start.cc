/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLTestMD.h"

extern const CHBTraceInfo traceTestMD __asm__("d_09ce34ec");
extern int testMDRunning __asm__("d_09a38444");
extern int logPartitionMounted __asm__("d_09a38448");
extern int expectedDevicesAdded __asm__("d_09a3844c");
extern const char sIgnoreLameClient[] __asm__("s_095aed88");
extern const char sText[] __asm__("s_095ae8ac");
extern const char sCheckDevice[] __asm__("s_095aed68");
extern const char sCheckPhase2Device[] __asm__("s_095aed74");
extern const char sCheckMedium[] __asm__("s_095aee04");
extern const char sStartingUpPhase[] __asm__("s_095aee10");
extern const char sCounterStart[] __asm__("s_095aee24");
extern const char sCounterEnd[] __asm__("s_095aee28");
extern const char sEmpty[] __asm__("s_095ae8e8");
extern const char sTestMDMetainfoCouldNotBeReadFrom[] __asm__("s_095aee2c");
extern const char sOld[] __asm__("s_095aee58");
extern const char sTestMDUpdateTxtCouldNotBeWritten[] __asm__("s_095aee60");
extern const char sStartingUpPhase10[] __asm__("s_095aee88");

void CASWDLTestMD::readIgnoredLameClients(const CHBString &path)
{
    m_ignoredLameClients.clear();
    CAGetFFSDataTarget source;
    source.open(CSwdlString(path), 0, 1);
    CSwdlString line;
    while (source.readLine(line)) {
        if (line.startsWith(CSwdlString(sIgnoreLameClient))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_ignoredLameClients.append(value);
            }
        }
    }
}

void CASWDLTestMD::readCheckDevices(const CHBString &path)
{
    m_checkDevices.clear();
    m_checkPhase2Devices.clear();
    CAGetFFSDataTarget source;
    source.open(CSwdlString(path), 0, 1);
    CSwdlString line;
    while (source.readLine(line)) {
        if (line.startsWith(CSwdlString(sCheckDevice))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_checkDevices.append(value);
            }
        } else {
            int found;
            if ((found = (line.startsWith(CSwdlString(sCheckPhase2Device)) && m_phase != 3))) {
                int pos = line.indexOf(CSwdlString(sText));
                if (pos != -1) {
                    CSwdlString value = line.substr(pos + 1);
                    value = value.trimmed();
                    m_checkPhase2Devices.append(value);
                }
            }
        }
    }
}

void CASWDLTestMD::readIgnoredLameClients()
{
    m_ignoredLameClients.clear();
    for (int i = 0; i < m_metaInfo.count(); i++) {
        CSwdlString line(m_metaInfo[i]);
        if (line.startsWith(CSwdlString(sIgnoreLameClient))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_ignoredLameClients.append(value);
            }
        }
    }
}

void CASWDLTestMD::readCheckDevices()
{
    m_checkDevices.clear();
    m_checkPhase2Devices.clear();
    for (int i = 0; i < m_metaInfo.count(); i++) {
        CSwdlString line(m_metaInfo[i]);
        if (line.startsWith(CSwdlString(sCheckDevice))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_checkDevices.append(value);
            }
        } else if (line.startsWith(CSwdlString(sCheckPhase2Device))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_checkPhase2Devices.append(value);
            }
        }
    }
}

void CASWDLTestMD::readCheckMedia(const CHBString &path)
{
    m_checkMedia.clear();
    CAGetFFSDataTarget source;
    source.open(CSwdlString(path), 0, 1);
    CSwdlString line;
    while (source.readLine(line)) {
        if (line.startsWith(CSwdlString(sCheckMedium))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_checkMedia.append(value);
            }
        }
    }
}

void CASWDLTestMD::resume(const CHBList<CHBString> &info, int target, int scriptPending)
{
    m_78 = target;
    m_state = 2;
    if (scriptPending) {
        m_info = info;
        readPhase();
        readCheckMedia(CHBString(testScriptFile.c_str()));
        readCheckDevices(CHBString(testScriptFile.c_str()));
        readIgnoredLameClients(CHBString(testScriptFile.c_str()));
        m_timer.start(5000, 9);
    } else {
        m_phase = 1;
        readInfoFile();
        setPhase(2, 1);
        readCheckMedia(testInfoFile.toHBString());
        readCheckDevices(testInfoFile.toHBString());
        readIgnoredLameClients(testInfoFile.toHBString());
        m_timer.start(5000, 18);
    }
    readCounter();
    CSwdlString text(sStartingUpPhase);
    (((text += m_phase) += CSwdlString(sCounterStart)) += m_counter) += CSwdlString(sCounterEnd);
    logHeader(text);
}

void CASWDLTestMD::readCheckMedia()
{
    m_checkMedia.clear();
    for (int i = 0; i < m_metaInfo.count(); i++) {
        CSwdlString line(m_metaInfo[i]);
        if (line.startsWith(CSwdlString(sCheckMedium))) {
            int pos = line.indexOf(CSwdlString(sText));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                m_checkMedia.append(value);
            }
        }
    }
}

void CASWDLTestMD::start(int renameLog, const CHBString &path)
{
    CHBTrace trace(&traceTestMD);
    m_phase = 1;
    m_logPartition = sEmpty;
    if (!readMetaInfo(path)) {
        trace.error(sTestMDMetainfoCouldNotBeReadFrom, path.c_str());
        return;
    }
    if (renameLog) {
        CSwdlString name = logFile();
        CAWriteFFSDataTarget file;
        file.remove(name + CSwdlString(sOld));
        file.rename(name, name + CSwdlString(sOld));
    }
    m_state = 1;
    m_counter = 1;
    readCheckMedia();
    readCheckDevices();
    readIgnoredLameClients();
    if (!writeInfoFile()) {
        trace.error(sTestMDUpdateTxtCouldNotBeWritten);
        return;
    }
    setPhase(2, 1);
    logHeader(CSwdlString(sStartingUpPhase10));
    logConfiguration();
    m_timer.start(5000, 18);
}
