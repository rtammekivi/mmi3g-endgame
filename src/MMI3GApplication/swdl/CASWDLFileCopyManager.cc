/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"
#include "CSwdlTextCrc.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sFinalizeTarget[] __asm__("s_095b0a04");
extern const char sSWDLVersionTxt[] __asm__("s_095b0a18");
extern const char sCheckFileCopyVersion[] __asm__("s_095b0a2c");
extern const char sTemporary[] __asm__("s_095b0a50");
extern const char sFormatUnsigned[] __asm__("s_095b0a5c");
extern const char sSetFileCopyVersionTo1[] __asm__("s_095b0a60");
extern const char sSetFileCopyVersionTo0[] __asm__("s_095b0a84");
extern const char sPersistence[] __asm__("s_095b0aa8");
extern const char sSetFileCopyVersionTo0VersionFile[] __asm__("s_095b0ab4");
extern const char sText[] __asm__("s_095b0af8");
extern const char sSetFileCopyVersionTo1ReadCRC[] __asm__("s_095b0afc");
extern const char sSetFileCopyVersionTo1CheckCRC[] __asm__("s_095b0b30");
extern const char sOpenBracket[] __asm__("s_095b0b6c");
extern const char sBackslash[] __asm__("s_095b0b70");
extern const char sDir[] __asm__("s_095b0b74");
extern const char sFile[] __asm__("s_095b0b78");
extern const char sCloseBracket[] __asm__("s_095b0b80");
extern const char sDefault[] __asm__("s_095b0b84");
extern const char sParent[] __asm__("s_095b0b8c");
extern const char sSlash[] __asm__("s_095b0b94");
extern const char sParentDirectory[] __asm__("s_095b0b98");
extern const char sTypeDirectory[] __asm__("s_095b0b9c");
extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sVersion[] __asm__("s_095b0ba0");
extern const char sNeedDigitalRight[] __asm__("s_095b0ba8");
extern const char sDefault2[] __asm__("s_095b0bc8");
extern const char sCheckAllUpdates[] __asm__("s_095b0bd4");
extern const char sCheckAllApplicationUpdates[] __asm__("s_095b0be4");
extern const char sTrue[] __asm__("s_095b0c00");
extern const char sCheckUpdate[] __asm__("s_095b0c08");
extern const char sCheckIfNotEqual[] __asm__("s_095b0c14");
extern const char sUseDowngradeModeForSelection[] __asm__("s_095b0c24");
extern const char sUpdateOnly[] __asm__("s_095b0c44");
extern const char sSssRecog[] __asm__("s_095b0c50");
extern const char sUsrBinMountSssRecogSh[] __asm__("s_095b0c5c");
extern const char sSssTts[] __asm__("s_095b0c78");
extern const char sUsrBinMountSssTtsSh[] __asm__("s_095b0c80");
extern const char sPostSpeechJobCall[] __asm__("s_095b0c9c");
extern const char sMntSdcard[] __asm__("s_095b0cb8");
extern const char sMountU[] __asm__("s_095b0cc4");
extern const char sRemountingRWWith[] __asm__("s_095b0cd0");
extern const char sText2[] __asm__("s_095b0cec");
extern const char sPreSpeechJobCalledKillSIGTERM[] __asm__("s_095b0cf0");
extern const char sStopLoopbackFailed[] __asm__("s_095b0d18");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int runCommand(const char *command) __asm__("FUN_085d08d4");
int sendSignal(int pid, int signal) __asm__("FUN_0804a80c");
int *errorNumber() __asm__("FUN_0804acc0");
int isRealDirectory(const CSwdlString &name) __asm__("FUN_0863bae4");

#define TRACE_ERROR(...)            \
    do {                            \
        trace.error(__VA_ARGS__);   \
    } while (0)
#define SWDL_VERIFY(condition, line) ((condition) || (hbAssertFailed(line, sSourceFile), 0))

CSwdlString CASWDLFileCopyManager::finalizeTarget(const CSwdlString &path)
{
    int position = path.indexOf(CSwdlString(sFinalizeTarget));
    if (position == 0)
        return CASWDownloadCtrlDataContainer::instance()->finalizePath() + path.substr(16);
    return path;
}

unsigned CASWDLFileCopyManager::installedVersion(const CHBString &path, int isDirectory, const CHBString &device)
{
    CHBTrace trace(&traceFileCopyManager);
    CAGetFFSDataTarget source;
    CSwdlString name(path + CHBString(sSWDLVersionTxt));
    if (trace.isEnabled(64))
        trace.debug(sCheckFileCopyVersion, name.c_str(), path.c_str());
    CSwdlString temporary(path + CHBString(sTemporary));
    CSwdlString line;
    unsigned version = 0;
    if (!source.open(name, 1, 1) || !source.readLine(line) || scanText(line.c_str(), sFormatUnsigned, &version) != 1) {
        int exists;
        if ((exists = ((isDirectory && (source.isDirectory(CSwdlString(path), 0) || source.isDirectory(temporary, 0)))
                       || (!isDirectory && (source.exists(CSwdlString(path), 0) || source.exists(temporary, 0)))))) {
            TRACE_ERROR(sSetFileCopyVersionTo1, name.c_str(), line.c_str());
            return 1;
        }
        TRACE_ERROR(sSetFileCopyVersionTo0, name.c_str(), line.c_str());
        return 0;
    }
    int missing;
    if ((missing = ((isDirectory && !source.isDirectory(CSwdlString(path), 0) && !source.isDirectory(temporary, 0))
                    || (!isDirectory && !source.exists(CSwdlString(path), 0) && !source.exists(temporary, 0)
                        && device != CHBString(sPersistence))))) {
        TRACE_ERROR(sSetFileCopyVersionTo0VersionFile, name.c_str());
        return 0;
    }
    if (source.readLine(line)) {
        unsigned expected = 0;
        if (scanText(line.c_str(), sText, &expected) != 1) {
            TRACE_ERROR(sSetFileCopyVersionTo1ReadCRC, name.c_str(), line.c_str(), version);
            return 1;
        }
        CSwdlTextCrc crc(1);
        crc.update(version);
        unsigned value = crc.value();
        if (value != expected) {
            TRACE_ERROR(sSetFileCopyVersionTo1CheckCRC, name.c_str(), line.c_str(), value, expected, version);
            return 1;
        }
    }
    return version;
}

bool CASWDLFileCopyManager::isInMetaInfo(const CASWDLFileCopyInfo &info)
{
    CSwdlString section(sOpenBracket);
    section << CSwdlString(info.m_device) << CSwdlString(sBackslash) << CSwdlString(info.m_module)
            << CSwdlString(sBackslash) << info.m_hardware << CSwdlString(sBackslash) << CSwdlString(info.m_18)
            << CSwdlString(sBackslash) << CSwdlString(info.m_isDirectory ? sDir : sFile) << CSwdlString(sCloseBracket);
    return CASWDownloadCtrlDataContainer::instance()->metaInfo()->find(section.toLower()) != -1;
}

CSwdlString CASWDLFileCopyManager::versionedTarget(const CASWDLFileCopyInfo &info)
{
    if (info.m_14c == CHBString(sDefault))
        return CSwdlString(info.targetPath());
    else
        return CSwdlString(info.targetPath() + CHBString(sParent) + info.m_14c);
}

void CASWDLFileCopyManager::removeTrailingSlash(CSwdlString &path)
{
    if (path.endsWith(CSwdlString(sSlash)))
        path = path.substr(0, path.length() - 1);
}

CHBString CASWDLFileCopyManager::installedVariant(const CHBString &path, const CHBString &variant)
{
    if (variant == CHBString(sDefault)) {
        return variant;
    } else {
        CAGetFFSDataTarget source;
        CSwdlString name;
        CSwdlString type;
        source.openDirectory(CSwdlString(path + CHBString(sParentDirectory)));
        while (source.readDirectory(name, type)) {
            if (type == sTypeDirectory && isRealDirectory(name))
                break;
            name = CSwdlString(sEmpty);
        }
        if (name.isEmpty())
            return CHBString(sDefault);
        if (name.endsWith(CSwdlString(sTemporary)))
            return name.substr(0, name.length() - CSwdlString(sTemporary).length()).toHBString();
        return CHBString(name.c_str());
    }
}

CSwdlString CASWDLFileCopyManager::numberedSection(const CSwdlString &section, int number)
{
    if (number == 1)
        return section;
    CSwdlString result;
    result << section.substr(0, section.length() - 1) << CSwdlString(sBackslash) << number << CSwdlString(sCloseBracket);
    return result;
}

int CASWDLFileCopyManager::newestLicensedSection(const CSwdlString &section)
{
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    CSwdlString base = metaInfo->sectionName(section);
    int newest = -1;
    CSwdlString name;
    unsigned char number = 1;
    CSwdlString version;
    CSwdlString right;
    unsigned newestVersion = 0;
    do {
        name = numberedSection(base, number);
        version = metaInfo->value(name, CSwdlString(sVersion));
        if (!version.isEmpty()) {
            unsigned value = 0;
            scanText(version.c_str(), sFormatUnsigned, &value);
            right = metaInfo->value(name, CSwdlString(sNeedDigitalRight));
            if (value > newestVersion && metaInfo->hasDigitalRight(right)) {
                newestVersion = value;
                newest = metaInfo->find(name);
            }
            number++;
        }
    } while (!version.isEmpty());
    return newest;
}

CSwdlString CASWDLFileCopyManager::deviceSection(const CASWDLFileCopyInfo &info)
{
    return CSwdlString(sOpenBracket) + CSwdlString(info.m_device) + CSwdlString(sCloseBracket);
}

bool CASWDLFileCopyManager::isSelected(const CASWDLFileCopyInfo &info)
{
    return indexOf(m_selected, selectionKey(info)) != -1;
}

int CASWDLFileCopyManager::isUpdateForced(const CASWDLFileCopyInfo &info)
{
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    CSwdlString device = CSwdlString(sOpenBracket) + CSwdlString(info.m_device) + CSwdlString(sCloseBracket);
    CSwdlString module;
    module << CSwdlString(sOpenBracket) << CSwdlString(info.m_device) << CSwdlString(sBackslash) << CSwdlString(info.m_module)
           << CSwdlString(sBackslash) << info.m_hardware << CSwdlString(sDefault2)
           << CSwdlString(info.m_isDirectory ? sDir : sFile) << CSwdlString(sCloseBracket);
    return metaInfo->isSet(CSwdlString(sCheckAllUpdates)) || metaInfo->isSet(CSwdlString(sCheckAllApplicationUpdates))
        || metaInfo->value(device, CSwdlString(sCheckAllUpdates)).compare(CSwdlString(sTrue), 1) == 0
        || metaInfo->value(device, CSwdlString(sCheckAllApplicationUpdates)).compare(CSwdlString(sTrue), 1) == 0
        || metaInfo->value(module, CSwdlString(sCheckUpdate)).compare(CSwdlString(sTrue), 1) == 0
        || ((metaInfo->isSet(CSwdlString(sCheckIfNotEqual))
             || metaInfo->value(device, CSwdlString(sCheckIfNotEqual)).compare(CSwdlString(sTrue), 1) == 0)
            && info.m_version != info.m_144);
}

int CASWDLFileCopyManager::isDowngradeMode(const CASWDLFileCopyInfo &info)
{
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    return metaInfo->isSet(CSwdlString(sUseDowngradeModeForSelection))
        || metaInfo->value(CSwdlString(sOpenBracket) + CSwdlString(info.m_device) + CSwdlString(sCloseBracket), CSwdlString(sUseDowngradeModeForSelection))
                .compare(CSwdlString(sTrue), 1) == 0;
}

bool CASWDLFileCopyManager::isUpdateOnly(const CASWDLFileCopyInfo &info)
{
    return CASWDownloadCtrlDataContainer::instance()->metaInfo()
               ->value(CSwdlString(sOpenBracket) + CSwdlString(info.m_device) + CSwdlString(sCloseBracket), CSwdlString(sUpdateOnly))
               .compare(CSwdlString(sTrue), 1) == 0;
}

bool CASWDLFileCopyManager::isUpdate(const CASWDLFileCopyInfo &info)
{
    int forced = isUpdateForced(info);
    int supported = isHardwareSupported(info);
    return ((info.m_188 && info.m_144) || !info.m_188) && (info.m_version < info.m_144 || (forced && info.m_version))
        && (info.m_14c == info.m_18 || (!info.m_144 && !isSelected(info))) && supported;
}

void CASWDLFileCopyManager::postSpeechJob(const CASWDLFileCopyInfo &info)
{
    CHBTrace trace(&traceFileCopyManager);
    CHBString script;
    if (info.m_device == CHBString(sSssRecog))
        script = sUsrBinMountSssRecogSh;
    else if (info.m_device == CHBString(sSssTts))
        script = sUsrBinMountSssTtsSh;
    if (script.length() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sPostSpeechJobCall, script.c_str());
        runCommand(script.c_str());
    }
}

void CASWDLFileCopyManager::remountTarget()
{
    CHBTrace trace(&traceFileCopyManager);
    CSwdlString path = CASWDownloadCtrlDataContainer::instance()->finalizePath();
    if (path.startsWith(CSwdlString(sMntSdcard))) {
        CSwdlString command = CSwdlString(sMountU) + path;
        if (trace.isEnabled(64))
            trace.debug(sRemountingRWWith, path.c_str(), command.c_str());
        runCommand(command.c_str());
    }
}

bool CASWDLFileCopyManager::isCopyNeeded(const CASWDLFileCopyInfo &info)
{
    int downgradeAllowed = CASWDownloadCtrlDataContainer::instance()->isDowngradeAllowed();
    int forced = isUpdateForced(info);
    int downgradeMode = isDowngradeMode(info);
    int updateOnly = isUpdateOnly(info);
    int supported = isHardwareSupported(info);
    return ((info.m_188 && info.m_144) || !info.m_188)
        && ((!downgradeMode && info.m_version > info.m_144)
            || (downgradeAllowed && (info.m_version < info.m_144 && info.m_version) && !updateOnly) || (forced && info.m_version)
            || (downgradeMode && info.m_version && info.m_version < info.m_144))
        && (info.m_14c == info.m_18 || (!info.m_144 && !isSelected(info))) && supported;
}

long long CASWDLFileCopyManager::installedSize(const CASWDLFileCopyInfo &info)
{
    CAGetFFSDataTarget source;
    if (info.m_isDirectory)
        return source.directorySize(CSwdlString(info.targetPath()));
    int size = source.size(CSwdlString(info.targetPath()));
    return size < 0 ? 0 : size;
}

bool CASWDLFileCopyManager::stopLoopback(const CHBString &file)
{
    CHBTrace trace(&traceFileCopyManager);
    CAGetFFSDataTarget source;
    CSwdlString line;
    int pid = -1;
    int stopped;
    if ((stopped = (SWDL_VERIFY(source.open(CSwdlString(file), 1, 1), 2719) && SWDL_VERIFY(source.readLine(line), 2720)
        && SWDL_VERIFY(scanText(line.c_str(), sText2, &pid) == 1, 2721) && SWDL_VERIFY(sendSignal(pid, 15) == 0, 2722)))) {
        trace.info(sPreSpeechJobCalledKillSIGTERM, pid);
        return 1;
    }
    TRACE_ERROR(sStopLoopbackFailed, file.c_str(), line.c_str(), pid, *errorNumber());
    return 0;
}
