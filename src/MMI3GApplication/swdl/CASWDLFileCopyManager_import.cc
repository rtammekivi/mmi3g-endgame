/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sFormatVersions[] __asm__("s_095b0f54");
extern const char sFormatVersionName[] __asm__("s_095b0f88");
extern const char sFormatInstalled[] __asm__("s_095b0fb4");
extern const char sTODO[] __asm__("s_095b0fe0");
extern const char sDONE[] __asm__("s_095b0fe8");
extern const char sNO[] __asm__("s_095b0ff0");
extern const char sFileCopyImported[] __asm__("s_095b100c");
extern const char sDir[] __asm__("s_095b0b74");
extern const char sFile[] __asm__("s_095b0b78");
extern const char sDel[] __asm__("s_095b0ff4");
extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sHDD[] __asm__("s_095b0ffc");
extern const char sCheck[] __asm__("s_095b1004");
extern const char sDeleteFilesBeforeCopy[] __asm__("s_095b105c");
extern const char sDeleteModules[] __asm__("s_095b1078");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");
int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");
char *copyText(char *to, const char *from) __asm__("FUN_08048cd0");
int bootDeviceOf(const CSwdlString &device, const CSwdlString &module) __asm__("FUN_0860b558");

void CASWDLFileCopyManager::import(const CHBList<CHBString> &entries)
{
    CHBTrace trace(&traceFileCopyManager);
    if (!m_infos)
        hbAssertFailed(561, sSourceFile);
    char device[32];
    char module[32];
    char installed[32];
    char variant[32];
    char version[32];
    char state[32];
    CASWDLFileCopyInfoVector &infos = *m_infos;
    unsigned hardware;
    unsigned hardwareVersion = 0;
    unsigned installedVersion = 0;
    unsigned newVersion = 0;
    version[0] = 0;
    state[0] = 0;
    for (int i = 0; i < infos.count(); i++) {
        CASWDLFileCopyInfo &info = infos[i];
        int k;
        for (k = 0; k < entries.count(); k++) {
            if (scanText(entries[k].c_str(), sFormatVersions, device, &hardware, module, &hardwareVersion, installed, variant,
                         state, &installedVersion, version, &newVersion) != 10) {
                if (scanText(entries[k].c_str(), sFormatVersionName, device, &hardware, module, &hardwareVersion, installed,
                             variant, state, &installedVersion, version) != 9) {
                    scanText(entries[k].c_str(), sFormatInstalled, device, &hardware, module, &hardwareVersion, installed,
                             variant, state, &installedVersion);
                    copyText(version, installed);
                }
            }
            int found = info.m_device == CHBString(device) && info.m_module == CHBString(module) && info.m_18 == CHBString(version);
            if (found) {
                info.m_134 = installed;
                break;
            }
        }
        if (k < entries.count()) {
            info.m_130 = installedVersion;
            info.m_148 = newVersion;
        } else {
            info.m_148 = info.m_144;
        }
        if (k < entries.count() && (info.m_144 != newVersion || compareText(info.m_14c.c_str(), version) != 0))
            info.m_13c = 1;
        if (compareTextIgnoreCase(state, sTODO) == 0) {
            int bootDevice = bootDeviceOf(CSwdlString(info.m_device), CSwdlString(info.m_module));
            int currentBootDevice = CASWDownloadCtrlDataContainer::instance()->bootDevice();
            if (k >= entries.count() || bootDevice != currentBootDevice)
                info.m_1ac = 1;
            else
                info.m_1ac = 0;
            info.m_138 = 0;
        } else if (compareTextIgnoreCase(state, sDONE) == 0) {
            info.m_1ac = info.m_1b0 ? 3 : 1;
            if (k >= entries.count())
                info.m_138 = 0;
            else
                info.m_138 = 1;
        } else if (compareTextIgnoreCase(state, sNO) == 0) {
            info.m_1ac = info.m_1b0 ? 3 : 1;
            if (installedVersion != newVersion)
                hbAssertFailed(671, sSourceFile);
            if (compareText(installed, version) != 0)
                hbAssertFailed(672, sSourceFile);
            info.m_138 = 0;
        }
        if (trace.isEnabled(64))
            trace.debug(sFileCopyImported, info.m_device.c_str(), info.m_module.c_str(), info.m_isDirectory ? sDir : sFile,
                        info.m_130, info.m_144, info.m_148, info.m_version, info.m_134.c_str(), info.m_14c.c_str(),
                        info.m_18.c_str(), info.m_1ac, info.m_138, info.m_160 ? sDel : sEmpty,
                        info.m_184 ? sHDD : sEmpty, info.m_188 ? sCheck : sEmpty);
        for (int n = 0; n < info.m_removeFiles.count(); n++)
            trace.info(sDeleteFilesBeforeCopy, info.m_removeFiles[n].c_str());
        for (int n = 0; n < info.m_removeModules.count(); n++)
            trace.info(sDeleteModules, info.m_removeModules[n].c_str());
    }
}
