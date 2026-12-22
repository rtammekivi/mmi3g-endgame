/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-defer-pop */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"
#include "CSwdlDataTarget.h"

extern const CHBTraceInfo traceRepeatCounter __asm__("d_09ce3cd4");
extern const CHBTraceInfo traceSaveCounter __asm__("d_09ce3c8c");
extern const CHBTraceInfo traceRestartFile __asm__("d_09ce3ecc");
extern const CHBTraceInfo traceRestart __asm__("d_09ce3d10");
extern const char sTheUpdateWithTheVirtualCDSWill[] __asm__("s_095b795c");
extern const char sUseSubDirs[] __asm__("s_095b843c");
extern const char sLoopSubDirs[] __asm__("s_095b8448");
extern const char sSaveCounter[] __asm__("s_095b8374");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sSaveCounterFailed[] __asm__("s_095b838c");
extern const char sNoRebootMmiAfterDownload[] __asm__("s_095b7a38");
extern const char sText[] __asm__("s_095b7830");
extern const char sDirectory[] __asm__("s_095b827c");
extern const char s1[] __asm__("s_095b81a8");

int CASWDownloadCtrlDataContainer::hasRestartFile() const
{
    CHBTrace trace(&traceRestartFile);
    CSwdlLock lock(&containerMutex);
    CAGetFFSDataTarget file;
    CSwdlString text;
    return file.open(restartPath(), 1, 1) && file.read(text);
}

void CASWDownloadCtrlDataContainer::setRestartVirtualCd()
{
    int isFailed = 0;
    CHBTrace trace(&traceRestart);
    CSwdlLock lock(&containerMutex);
    CAWriteFFSDataTarget file;
    unmountMedium();
    isFailed = !file.open(restartPath(), 1) || !file.writeValue(CSwdlString(sTheUpdateWithTheVirtualCDSWill));
    if (!isFailed)
        m_muInfo.m_isRestartRequired = 1;
}

void CASWDownloadCtrlDataContainer::prepareVirtualCd()
{
    CSwdlLock lock(&containerMutex);
    if (metaInfo()->isSet(CSwdlString(sUseSubDirs))) {
        if (metaInfo()->isSet(CSwdlString(sLoopSubDirs)))
            setRestartVirtualCd();
        deleteVirtualCdFlag();
    }
}

int CASWDownloadCtrlDataContainer::saveCounter(const CSwdlString &path, int value)
{
    CHBTrace trace(&traceSaveCounter);
    CSwdlLock lock(&containerMutex);
    trace.info(sSaveCounter, sPrefix, path.c_str(), value);
    CSwdlString text;
    text << value;
    CAWriteFFSDataTarget file;
    unmountMedium();
    if (!file.open(path, 1) || !file.writeValue(text) || !file.close()) {
        trace.info(sSaveCounterFailed, sPrefix, path.c_str(), value);
        return 0;
    }
    return 1;
}

void CASWDownloadCtrlDataContainer::initRepeatCounter()
{
    CHBTrace trace(&traceRepeatCounter);
    CSwdlLock lock(&containerMutex);
    CAGetFFSDataTarget file;
    if ((isMmiRebootRequired() && !metaInfo()->isSet(CSwdlString(sNoRebootMmiAfterDownload)) &&
         !file.exists(repeatCounterPath(), 0)) != 0) {
        if (saveCounter(repeatCounterPath(), 1))
            m_muInfo.m_repeatCounter = 1;
    }
}

CSwdlString CASWDownloadCtrlDataContainer::path(int type) const
{
    CSwdlLock lock(&containerMutex);
    if (type == 1)
        return m_path1;
    if (type == 2)
        return m_path2;
    if (type == 4)
        return m_path4;
    return CSwdlString(sText);
}

int CASWDownloadCtrlDataContainer::saveValue(int value, const CSwdlString &name, int isRaw)
{
    CSwdlLock lock(&containerMutex);
    CSwdlString path = CSwdlString(sDirectory) + name;
    CAGetFFSDataTarget source;
    if (source.exists(path, 0))
        return 1;
    int isSaved = 0;
    CAWriteFFSDataTarget file;
    if (file.makeDirectories(path) && file.open(path, isRaw) && file.writeValue(value))
        isSaved = 1;
    return isSaved;
}

int CASWDownloadCtrlDataContainer::saveValue(unsigned char value, const CSwdlString &name, int isRaw)
{
    CSwdlLock lock(&containerMutex);
    CSwdlString path = CSwdlString(sDirectory) + name;
    CAGetFFSDataTarget source;
    if (source.exists(path, 0))
        return 1;
    int isSaved = 0;
    CAWriteFFSDataTarget file;
    if (file.makeDirectories(path) && file.open(path, isRaw) && file.writeValue(value))
        isSaved = 1;
    return isSaved;
}

void CASWDownloadCtrlDataContainer::retryMedium()
{
    CSwdlLock lock(&containerMutex);
    if (m_mediumRetries < 3) {
        m_fileModes.setMode(0, deviceIds()->mmiId());
        closeFile(deviceIds()->mmiId());
        if (hasRestartFile())
            m_mediumDirectory = CSwdlString(s1);
        m_mediumRetries++;
        if (!readMetaInfo())
            m_timers->startMetaInfoRetry();
    } else {
        rejectMedium();
    }
}
