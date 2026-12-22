/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const unsigned long long largeCardSize __asm__("d_095b0f3c");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sStatvfsFailedFor[] __asm__("s_095b0dd4");
extern const char sStatvfsForUU[] __asm__("s_095b0dec");
extern const char sMntSdcard[] __asm__("s_095b0cb8");
extern const char sMountU[] __asm__("s_095b0cc4");
extern const char sRemountingRWWith[] __asm__("s_095b0e14");
extern const char sMkdosfsF32C32768[] __asm__("s_095b0e30");
extern const char sFormatingSDCard[] __asm__("s_095b0e48");
extern const char sFormatedSDCardReturns[] __asm__("s_095b0e64");
extern const char sStatForDeletedFiles[] __asm__("s_095b0e8c");
extern const char sStatForAllDeletedFiles[] __asm__("s_095b0eac");
extern const char sFormattedTxt[] __asm__("s_095b0ecc");
extern const char sCheckNeededSizeVsFreeSizeExists[] __asm__("s_095b0edc");
extern const char sCheckNeededSizeVsMediumSizeDoesn[] __asm__("s_095b0f08");

struct FileSystemStatus {
    unsigned long f_bsize;
    unsigned long f_frsize;
    unsigned long long f_blocks;
    unsigned long long f_bfree;
    unsigned long long f_bavail;
    int m_20[34];
};

int readFileSystemStatus(const char *path, FileSystemStatus *status) __asm__("FUN_086e90b4");
int runShellCommand(const char *command) __asm__("FUN_08049bcc");

#define TRACE_ERROR(...)            \
    do {                            \
        trace.error(__VA_ARGS__);   \
    } while (0)

bool CASWDLFileCopyManager::checkTargetSize(const CHBString &path, unsigned long long &needed, unsigned long long &available,
                                            unsigned long long &total)
{
    CHBTrace trace(&traceFileCopyManager);
    FileSystemStatus status;
    if (readFileSystemStatus(path.c_str(), &status)) {
        hbAssertFailed(1634, sSourceFile);
        TRACE_ERROR(sStatvfsFailedFor, path.c_str());
        return false;
    }
    trace.info(sStatvfsForUU, path.c_str(), status.f_bsize, status.f_frsize, status.f_blocks, status.f_bfree, status.f_bavail);
    available = status.f_bavail * status.f_frsize;
    total = status.f_blocks * status.f_frsize;
    unsigned long blockSize = status.f_frsize;
    CSwdlString name(path);
    int isLargeCard;
    if ((isLargeCard = (name.startsWith(CSwdlString(sMntSdcard)) && total >= largeCardSize))) {
        CSwdlString command = CSwdlString(sMountU) + name;
        if (trace.isEnabled(64))
            trace.debug(sRemountingRWWith, name.c_str(), command.c_str());
        runShellCommand(command.c_str());
        command = CSwdlString(sMkdosfsF32C32768) + name;
        if (trace.isEnabled(64))
            trace.debug(sFormatingSDCard, command.c_str(), name.c_str());
        int result = runShellCommand(command.c_str());
        if (result == -1 || ((result >> 8) & 0xff) != 0) {
            TRACE_ERROR(sFormatedSDCardReturns, command.c_str(), result, (result >> 8) & 0xff);
            return false;
        }
        if (trace.isEnabled(64))
            trace.debug(sFormatedSDCardReturns, command.c_str(), result, (result >> 8) & 0xff);
        return true;
    }
    long long deleted = 0;
    needed = 0;
    if (!m_infos)
        hbAssertFailed(1695, sSourceFile);
    for (int i = 0; i < m_infos->count(); i++) {
        const CASWDLFileCopyInfo &info = (*const_cast<const CASWDLFileCopyInfoVector *>(m_infos))[i];
        if (info.isFinalizeTarget() && info.m_1ac == 0) {
            needed += info.m_154;
            needed += info.m_15c * blockSize;
            long long size = installedSize(info);
            trace.info(sStatForDeletedFiles, info.targetPath().c_str(), size);
            deleted += size;
        }
    }
    available += deleted;
    trace.info(sStatForAllDeletedFiles, deleted);
    CSwdlString formatted(path + CHBString(sFormattedTxt));
    CAGetFFSDataTarget source;
    if (source.exists(formatted, 0)) {
        trace.info(sCheckNeededSizeVsFreeSizeExists, formatted.c_str());
        return needed <= available;
    }
    trace.info(sCheckNeededSizeVsMediumSizeDoesn, formatted.c_str());
    return needed <= total;
}
