/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStringVectorC1ERKS_=0x08635498 _ZN17CSwdlStringVectorC1Eii=0x0860f394 _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN7CHBListI11CSwdlMediumEixEi=0x0863596c _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZThn84_N12CASWDLTestMD7onTimerEi=0x08638008 */
#include "CASWDLTestMD.h"

extern const CHBTraceInfo traceTestMD __asm__("d_09ce34ec");
extern int testMDRunning __asm__("d_09a38444");
extern int logPartitionMounted __asm__("d_09a38448");
extern int expectedDevicesAdded __asm__("d_09a3844c");
extern const char sColon[] __asm__("s_095ae864");
extern const char sDecimal[] __asm__("s_095ae868");
extern const char sSourceFile[] __asm__("s_095ae850");
extern const char sTestMDSplitNameFailed[] __asm__("s_095ae86c");
extern const char sCounterEquals[] __asm__("s_095ae898");
extern const char sPhase[] __asm__("s_095ae8a4");
extern const char sEquals[] __asm__("s_095ae8ac");
extern const char sPhaseEquals[] __asm__("s_095ae8b0");
extern const char sNewline[] __asm__("s_095ae8bc");
extern const char sCounter[] __asm__("s_095ae8c0");
extern const char sTestMDMcdAllMediaNotValid[] __asm__("s_095ae8c8");
extern const char sEmpty[] __asm__("s_095ae8e8");
extern const char sInternalDrive[] __asm__("s_095ae8ec");
extern const char sDevCd0[] __asm__("s_095ae8fc");
extern const char sUSB[] __asm__("s_095ae908");
extern const char sDevUmass[] __asm__("s_095ae90c");
extern const char sSD1[] __asm__("s_095ae918");
extern const char sDevSdcard1[] __asm__("s_095ae91c");
extern const char sSD2[] __asm__("s_095ae92c");
extern const char sDevSdcard2[] __asm__("s_095ae930");
extern const char sSWUPDATE[] __asm__("s_095ae940");
extern const char sTestMDMcdFoundFor[] __asm__("s_095ae94c");
extern const char sTestMDMcdIgnoredFor[] __asm__("s_095ae970");
extern const char sTestMDMcdAllMediaNothingFits[] __asm__("s_095ae994");
extern const char sMountPathEmpty[] __asm__("s_095ae9b8");
extern const char sMetainfo2Txt[] __asm__("s_095ae9ec");
extern const char sCheckMedium[] __asm__("s_095aea10");
extern const char sFound[] __asm__("s_095ae9fc");
extern const char sNotFound[] __asm__("s_095aea04");
extern const char sLogPath[] __asm__("s_095aea34");
extern const char sLogPartition[] __asm__("s_095aea3c");
extern const char sMountU[] __asm__("s_095aea4c");
extern const char sHBpersistenceSWDLTestMDscriptSh[] __asm__("s_095aea58");
extern const char sBlank[] __asm__("s_095aea7c");
extern const char sCallingTestMDscriptShPre[] __asm__("s_095aea80");
extern const char sCallingTestMDscriptShPost[] __asm__("s_095aea9c");
extern const char sTestMDReboot[] __asm__("s_095aeabc");
extern const char sTypeEquals[] __asm__("s_095aeacc");
extern const char sTimeEquals[] __asm__("s_095aead4");
extern const char sHeaderStart[] __asm__("s_095aeadc");
extern const char sHeaderEnd[] __asm__("s_095aeaec");
extern const char sERRORWrongModePhaseIs[] __asm__("s_095aeb00");
extern const char sBoloMode[] __asm__("s_095aeb20");
extern const char sERRORRebootFailed[] __asm__("s_095aeb30");
extern const char sCheckMediaDetector[] __asm__("s_095aeb90");
extern const char sUseDSIv2True[] __asm__("s_095aeba8");
extern const char sPhase2[] __asm__("s_095aebbc");
extern const char sCounter1[] __asm__("s_095aebc8");
extern const char sCheckMedium2[] __asm__("s_095aebd8");
extern const char sCheckDevice[] __asm__("s_095aebe8");
extern const char sOpenBracket[] __asm__("s_095aebf8");
extern const char sBackslash[] __asm__("s_095aebfc");
extern const char sDummyApplicationTodo[] __asm__("s_095aec00");
extern const char sCheckPhase2Device[] __asm__("s_095aec34");
extern const char sIgnoreLameClient[] __asm__("s_095aec4c");
extern const char sLogPath2[] __asm__("s_095aec60");
extern const char sLogPartition2[] __asm__("s_095aec6c");
extern const char sDeviceIgnored[] __asm__("s_095aec7c");
extern const char sCheckDevice2[] __asm__("s_095aecd8");
extern const char sDeviceOk[] __asm__("s_095aecb0");
extern const char sDeviceNok[] __asm__("s_095aed08");
extern const char sERRORMissingMedia[] __asm__("s_095aed30");
extern const char sERRORMissingClient[] __asm__("s_095aed44");
extern const char sCheckMedia[] __asm__("s_095aed5c");
extern const char sCheckDevice3[] __asm__("s_095aed68");
extern const char sCheckPhase2Device2[] __asm__("s_095aed74");
extern const char sIgnoreLameClient2[] __asm__("s_095aed88");
extern const char sFilterLameClient[] __asm__("s_095aed9c");
extern const char sERRORLameClient[] __asm__("s_095aedc0");
extern const char sTestMDWaitForLame[] __asm__("s_095aedd4");
extern const char sTestMDWaitFor[] __asm__("s_095aedf0");

int hbScanf(const char *text, const char *fmt, ...) __asm__("FUN_0804b4d8");
int hbSystem(const char *command) __asm__("FUN_085d08d4");
void hbSleepMs(int ms) __asm__("FUN_08080784");

void CASWDLTestMD::splitName(const CSwdlString &fullName, CSwdlString &name, unsigned char &hardware)
{
    CHBTrace trace(&traceTestMD);
    name = fullName;
    hardware = 0;
    int pos = fullName.indexOf(CSwdlString(sColon));
    if (pos != -1) {
        unsigned value = 0;
        hbScanf(fullName.substr(pos + 1).c_str(), sDecimal, &value);
        if (value > 255)
            hbAssertFailed(1112, sSourceFile);
        hardware = value;
        name = fullName.substr(0, pos);
    } else {
        trace.error(sTestMDSplitNameFailed, fullName.c_str());
    }
}

void CASWDLTestMD::readCounter()
{
    for (int i = 0; i < m_info.count(); i++) {
        CSwdlString line(m_info[i]);
        if (line.startsWith(CSwdlString(sCounterEquals)))
            hbScanf(line.substr(10).c_str(), sDecimal, &m_counter);
    }
}

void CASWDLTestMD::readPhase()
{
    m_phase = 0;
    for (int i = 0; i < m_info.count(); i++) {
        CSwdlString line(m_info[i]);
        if (line.startsWith(CSwdlString(sPhase))) {
            int pos = line.indexOf(CSwdlString(sEquals));
            if (pos != -1) {
                CSwdlString value = line.substr(pos + 1);
                value = value.trimmed();
                int phase = 0;
                hbScanf(value.c_str(), sDecimal, &phase);
                if (phase < 1 || phase > 5)
                    hbAssertFailed(870, sSourceFile);
                m_phase = phase;
                return;
            }
        }
    }
    hbAssertFailed(878, sSourceFile);
}

void CASWDLTestMD::writePhase()
{
    CAWriteFFSDataTarget file;
    CSwdlString target(testScriptFile);
    CSwdlString obsolete(testInfoFile);
    unsigned char phase = m_phase + 1;
    if (m_phase == 4) {
        setPhase(7, 1);
        target = testInfoFile;
        obsolete = testScriptFile;
        phase = 1;
    }
    file.open(target, 1);
    for (int i = 0; i < m_info.count(); i++) {
        CSwdlString line(m_info[i]);
        if (line.startsWith(CSwdlString(sPhase))) {
            line = CSwdlString(sPhaseEquals);
            line += phase;
            file.write(line + CSwdlString(sNewline));
        } else if (line.startsWith(CSwdlString(sCounter))) {
            line = CSwdlString(sCounterEquals);
            line += m_counter + 1;
            file.write(line + CSwdlString(sNewline));
        } else {
            file.write(line + CSwdlString(sNewline));
        }
    }
    file.close();
    file.remove(obsolete);
}

CHBString CASWDLTestMD::mountPath(const CSwdlString &medium)
{
    CHBTrace trace(&traceTestMD);
    if (CSGMediaDetectorClientBase::m_broker->mediaState() != 2) {
        trace.error(sTestMDMcdAllMediaNotValid);
        return CHBString(sEmpty);
    }
    CHBString device;
    if (medium == sInternalDrive)
        device = sDevCd0;
    else if (medium == sUSB)
        device = sDevUmass;
    else if (medium == sSD1)
        device = sDevSdcard1;
    else if (medium == sSD2)
        device = sDevSdcard2;
    else
        hbAssertFailed(1065, sSourceFile);
    for (int i = 0; i < m_media.count(); i++) {
        int found = m_media[i].m_device.find(device) == m_media[i].m_device.begin()
            && m_media[i].m_type == CHBString(sSWUPDATE);
        if (found) {
            if (trace.isEnabled(64))
                trace.debug(sTestMDMcdFoundFor, m_media[i].m_mountPath.c_str(), m_media[i].m_device.c_str(),
                            m_media[i].m_type.c_str(), medium.c_str());
            return m_media[i].m_mountPath;
        }
        if (trace.isEnabled(64))
            trace.debug(sTestMDMcdIgnoredFor, m_media[i].m_mountPath.c_str(), m_media[i].m_device.c_str(),
                        m_media[i].m_type.c_str(), medium.c_str());
    }
    trace.error(sTestMDMcdAllMediaNothingFits);
    return CHBString(sEmpty);
}

int CASWDLTestMD::checkMedium(const CSwdlString &medium)
{
    CHBTrace trace(&traceTestMD);
    CHBString path = mountPath(medium);
    if (path.isEmpty()) {
        trace.info(sMountPathEmpty, medium.c_str());
        return 0;
    }
    int found;
    {
        CAGetFFSDataTarget source;
        CSwdlString file(path + CHBString(sMetainfo2Txt));
        found = source.exists(file, 0);
        trace.info(sCheckMedium, file.c_str(), found ? sFound : sNotFound, medium.c_str());
    }
    return found;
}

CSwdlString CASWDLTestMD::logPath(const CHBList<CHBString> &info)
{
    for (int i = 0; i < info.count(); i++) {
        CSwdlString line(info[i]);
        if (line.startsWith(CSwdlString(sLogPath))) {
            int pos = line.indexOf(CSwdlString(sEquals));
            if (pos == -1)
                hbAssertFailed(526, sSourceFile);
            CSwdlString path = line.substr(pos + 1);
            path = path.trimmed();
            return path;
        }
    }
    hbAssertFailed(533, sSourceFile);
    return CSwdlString(sEmpty);
}

CSwdlString CASWDLTestMD::logFile()
{
    if (!logPartitionMounted) {
        logPartitionMounted = 1;
        if (m_logPartition.isEmpty()) {
            if (m_metaInfo.count() != 0)
                hbAssertFailed(479, sSourceFile);
            if (m_info.count() < 1)
                hbAssertFailed(480, sSourceFile);
            for (int i = 0; i < m_info.count(); i++) {
                CSwdlString line(m_info[i]);
                if (line.startsWith(CSwdlString(sLogPartition))) {
                    int pos = line.indexOf(CSwdlString(sEquals));
                    if (pos == 0)
                        hbAssertFailed(488, sSourceFile);
                    m_logPartition = line.substr(pos + 1).toHBString();
                    m_logPartition = m_logPartition.trim();
                    break;
                }
            }
        }
        if (!m_logPartition.isEmpty())
            hbSystem((CHBString(sMountU) + m_logPartition).c_str());
    }
    if (m_metaInfo.count() > 0) {
        if (m_info.count() != 0)
            hbAssertFailed(504, sSourceFile);
        return logPath(m_metaInfo);
    }
    if (m_metaInfo.count() != 0)
        hbAssertFailed(509, sSourceFile);
    if (m_info.count() < 1)
        hbAssertFailed(510, sSourceFile);
    return logPath(m_info);
}

void CASWDLTestMD::reboot()
{
    CHBTrace trace(&traceTestMD);
    CSwdlString script(sHBpersistenceSWDLTestMDscriptSh);
    CAGetFFSDataTarget source;
    if (source.exists(script, 0)) {
        (script += CSwdlString(sBlank)) += m_counter;
        trace.info(sCallingTestMDscriptShPre);
        hbSystem(script.c_str());
        trace.info(sCallingTestMDscriptShPost);
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlMmiControl *control = container->mmiControl();
    int type;
    if (m_phase == 2) {
        type = 1;
        control->setBoloMode(1, 1);
    } else if (m_phase == 4) {
        type = 2;
        control->setBoloMode(0, 0);
    } else {
        type = 3;
        control->setBoloMode(0, 1);
    }
    CSwdlString time = container->timeString();
    CSwdlString text(sTestMDReboot);
    ((((text += m_phase) += CSwdlString(sTypeEquals)) += type) += CSwdlString(sTimeEquals)) += time;
    trace.info(text.c_str());
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    log(file, text + CSwdlString(sNewline));
    m_restarting = 1;
    requestRestart();
}

void CASWDLTestMD::logHeader(const CSwdlString &text)
{
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    log(file, CSwdlString(sHeaderStart) + text + CSwdlString(sHeaderEnd));
}

void CASWDLTestMD::logWrongMode()
{
    int boloMode = CASWDownloadCtrlDataContainer::instance()->isBoloMode();
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    CSwdlString text(sERRORWrongModePhaseIs);
    (((text += m_phase) += CSwdlString(sBoloMode)) += boloMode) += CSwdlString(sNewline);
    log(file, text);
}

void CASWDLTestMD::logRebootFailed()
{
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    log(file, CSwdlString(sERRORRebootFailed));
}

int CASWDLTestMD::writeInfoFile()
{
    int i;
    CAWriteFFSDataTarget file;
    CSwdlString name(testScriptFile);
    file.makeDirectories(testScriptFile);
    if (!file.open(name, 1))
        return 0;
    int failed0 = file.write(CSwdlString(sCheckMediaDetector)) ^ 1;
    if (failed0)
        return 0;
    int headerFailed = !file.write(CSwdlString(sUseDSIv2True)) || !file.write(CSwdlString(sPhase2))
        || !file.write(CSwdlString(sCounter1));
    if (headerFailed)
        return 0;
    for (i = 0; i < m_checkMedia.count(); i++) {
        int failed1 = file.write(CSwdlString(sCheckMedium2) + m_checkMedia[i] + CSwdlString(sNewline)) ^ 1;
        if (failed1)
            return 0;
    }
    CSwdlString line;
    for (i = 0; i < m_checkDevices.count(); i++) {
        int failed2 = file.write(CSwdlString(sCheckDevice) + m_checkDevices[i] + CSwdlString(sNewline)) ^ 1;
        if (failed2)
            return 0;
        CSwdlString device;
        unsigned char hardware = 0;
        splitName(m_checkDevices[i], device, hardware);
        line = CSwdlString(sOpenBracket) + device + CSwdlString(sBackslash);
        (line += hardware) += CSwdlString(sDummyApplicationTodo);
        if (!file.write(line))
            return 0;
    }
    for (i = 0; i < m_checkPhase2Devices.count(); i++) {
        int failed3 = file.write(CSwdlString(sCheckPhase2Device) + m_checkPhase2Devices[i] + CSwdlString(sNewline)) ^ 1;
        if (failed3)
            return 0;
        CSwdlString device;
        unsigned char hardware = 0;
        splitName(m_checkPhase2Devices[i], device, hardware);
        line = CSwdlString(sOpenBracket) + device + CSwdlString(sBackslash);
        (line += hardware) += CSwdlString(sDummyApplicationTodo);
        if (!file.write(line))
            return 0;
    }
    for (i = 0; i < m_ignoredLameClients.count(); i++) {
        int failed4 = file.write(CSwdlString(sIgnoreLameClient) + m_ignoredLameClients[i] + CSwdlString(sNewline)) ^ 1;
        if (failed4)
            return 0;
    }
    int failed5 = file.write(CSwdlString(sLogPath2) + logFile() + CSwdlString(sNewline)) ^ 1;
    if (failed5)
        return 0;
    if (!m_logPartition.isEmpty()) {
        int failed6 = file.write(CSwdlString(sLogPartition2) + CSwdlString(m_logPartition) + CSwdlString(sNewline)) ^ 1;
        if (failed6)
            return 0;
    }
    return 1;
}

int CASWDLTestMD::checkDevice(const CSwdlString &fullName, int phase2)
{
    CHBTrace trace(&traceTestMD);
    if (phase2 && m_phase == 3) {
        trace.info(sDeviceIgnored, fullName.c_str());
        return 1;
    }
    CSwdlString name;
    unsigned char hardware = 0;
    splitName(fullName, name, hardware);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    trace.info(sCheckDevice2, fullName.c_str(), name.c_str(), hardware, phase2, m_phase);
    const CSwdlDeviceVector &devices = container->devices();
    for (int i = 0; i < devices.count(); i++) {
        int found;
        if ((found = (devices[i].name() == name && devices[i].hardware() == hardware))) {
            trace.info(sDeviceOk, name.c_str(), hardware, devices[i].name().c_str(), devices[i].hardware());
            return 1;
        } else {
            trace.info(sDeviceNok, name.c_str(), hardware, devices[i].name().c_str(), devices[i].hardware());
        }
    }
    return 0;
}

void CASWDLTestMD::logList(CAWriteFFSDataTarget &file, const CSwdlString &prefix, const CSwdlStringVector &names)
{
    for (int i = 0; i < names.count(); i++)
        log(file, prefix + CSwdlString(sBlank) + names[i] + CSwdlString(sNewline));
}

void CASWDLTestMD::logMissingMedia(const CSwdlStringVector &media)
{
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    logList(file, CSwdlString(sERRORMissingMedia), media);
}

void CASWDLTestMD::logMissingClients(const CSwdlStringVector &clients)
{
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    logList(file, CSwdlString(sERRORMissingClient), clients);
}

void CASWDLTestMD::logConfiguration()
{
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    logList(file, CSwdlString(sCheckMedia), m_checkMedia);
    logList(file, CSwdlString(sCheckDevice3), m_checkDevices);
    logList(file, CSwdlString(sCheckPhase2Device2), m_checkPhase2Devices);
    logList(file, CSwdlString(sIgnoreLameClient2), m_ignoredLameClients);
}

void CASWDLTestMD::readInfoFile()
{
    m_info.clear();
    CAGetFFSDataTarget source;
    source.open(testInfoFile, 0, 1);
    CSwdlString line;
    while (source.readLine(line))
        m_info.append(line.toHBString());
}

int CASWDLTestMD::readMetaInfo(const CHBString &path)
{
    m_metaInfo.clear();
    CAGetFFSDataTarget source;
    int failed = source.open(CSwdlString(path + CHBString(sMetainfo2Txt)), 0, 1) ^ 1;
    if (failed)
        return 0;
    CSwdlString line;
    while (source.readLine(line)) {
        m_metaInfo.append(line.toHBString());
        if (line.startsWith(CSwdlString(sLogPartition))) {
            int pos = line.indexOf(CSwdlString(sEquals));
            if (pos == -1)
                hbAssertFailed(555, sSourceFile);
            m_logPartition = line.substr(pos + 1).toHBString();
            m_logPartition = m_logPartition.trim();
        }
    }
    return 1;
}

CSwdlStringVector CASWDLTestMD::missingMedia()
{
    CHBTrace trace(&traceTestMD);
    CSwdlStringVector missing(m_checkMedia);
    if (CSGMediaDetectorClientBase::m_broker->mediaState() != 2) {
        trace.error(sTestMDMcdAllMediaNotValid);
    } else {
        for (int i = missing.count() - 1; i >= 0; i--) {
            if (checkMedium(missing[i]))
                missing.remove(i);
        }
    }
    return missing;
}

void CASWDLTestMD::logLameClients(const CSwdlStringVector &clients)
{
    CHBTrace trace(&traceTestMD);
    CSwdlStringVector lame(1, 1);
    for (int i = 0; i < clients.count(); i++) {
        int j;
        for (j = 0; j < m_ignoredLameClients.count(); j++) {
            trace.info(sFilterLameClient, clients[i].c_str(), m_ignoredLameClients[i].c_str());
            if (clients[i].endsWith(CSwdlString(sColon) + m_ignoredLameClients[j]))
                break;
        }
        if (j >= m_ignoredLameClients.count())
            lame.append(clients[i]);
    }
    CAWriteFFSDataTarget file;
    file.makeDirectories(logFile());
    file.openAppend(logFile());
    logList(file, CSwdlString(sERRORLameClient), lame);
}

CSwdlStringVector CASWDLTestMD::missingDevices()
{
    CSwdlStringVector missing(m_checkDevices);
    for (int i = missing.count() - 1; i >= 0; i--) {
        if (checkDevice(missing[i], 0))
            missing.remove(i);
    }
    CSwdlStringVector phase2(m_checkPhase2Devices);
    for (int i = phase2.count() - 1; i >= 0; i--) {
        if (checkDevice(phase2[i], 1))
            phase2.remove(i);
    }
    for (int i = phase2.count() - 1; i >= 0; i--)
        missing.append(phase2[i]);
    return missing;
}

void CASWDLTestMD::check()
{
    CHBTrace trace(&traceTestMD);
    int waiting = m_timer.isRunning();
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (!expectedDevicesAdded) {
        for (int i = 0; i < m_checkDevices.count(); i++) {
            CSwdlString name;
            unsigned char hardware = 0;
            splitName(m_checkDevices[i], name, hardware);
            container->addExpectedDevice(name);
        }
        for (int i = 0; i < m_checkPhase2Devices.count(); i++) {
            CSwdlString name;
            unsigned char hardware = 0;
            splitName(m_checkPhase2Devices[i], name, hardware);
            container->addExpectedDevice(name);
        }
        expectedDevicesAdded = 1;
    }
    CSwdlStringVector lame(container->lameClients());
    if (lame.count() > 0 && waiting > 0) {
        CHBString text;
        for (int i = 0; i < lame.count(); i++)
            text.append((lame[i] + CSwdlString(sBlank)).toHBString());
        if (trace.isEnabled(64))
            trace.debug(sTestMDWaitForLame, text.c_str());
        return;
    }
    CSwdlStringVector missing = missingDevices();
    if (missing.count() > 0 && waiting > 0) {
        CHBString text;
        for (int i = 0; i < missing.count(); i++)
            text.append((missing[i] + CSwdlString(sBlank)).toHBString());
        if (trace.isEnabled(64))
            trace.debug(sTestMDWaitFor, text.c_str());
        return;
    }
    if (lame.count() > 0 && waiting == 0)
        logLameClients(lame);
    if (missing.count() > 0 && waiting == 0)
        logMissingClients(missing);
    if (waiting == 0) {
        CSwdlStringVector media = missingMedia();
        if (media.count() > 0)
            logMissingMedia(media);
        setOnOffState(1);
        if (!isBoloModeExpected())
            logWrongMode();
        if (m_state != 1)
            writePhase();
        reboot();
        m_state = 3;
        m_timer.start(375000, 1);
    }
}

void CASWDLTestMD::onTimer(int timer)
{
    CHBTrace trace(&traceTestMD);
    if (m_timer.isExpired(timer)) {
        if (m_state == 1) {
            check();
        } else {
            if (m_state == 3) {
                logRebootFailed();
                for (;;)
                    hbSleepMs(1000);
            }
            if (m_state != 2)
                hbAssertFailed(126, sSourceFile);
            check();
        }
    }
}
