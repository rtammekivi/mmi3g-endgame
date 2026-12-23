/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListIS_I17CASWDLCheckResultEE6appendERKS1_=0x08646598 _ZN7CHBListIS_I9CHBStringEE6appendERKS1_=0x0858cbb8 _ZNK7CHBListI17CASWDLCheckResultEixEi=0x0860de48 */
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sNO[] __asm__("s_095b0ff0");
extern const char sCached[] __asm__("s_095b12dc");
extern const char sFormatCheckResult[] __asm__("s_095b12ec");
extern const char sColon[] __asm__("s_095b1310");
extern const char sComma[] __asm__("s_095b1314");
extern const char sFormatDepends[] __asm__("s_095b1318");
extern const char sFormatNotActivated[] __asm__("s_095b133c");
extern const char sFinalizeKey[] __asm__("s_095b1360");
extern const char sFormatNoFinalize[] __asm__("s_095b1370");
extern const char sFormatUpgrade[] __asm__("s_095b13d0");
extern const char sFormatNoUpdate[] __asm__("s_095b13fc");
extern const char sFormatDowngrade[] __asm__("s_095b141c");
extern const char sYES[] __asm__("s_095b144c");
extern const char sFormatIncompatible[] __asm__("s_095b1450");
extern const char sRequiredName[] __asm__("s_095b1480");
extern const char sRequiredValue[] __asm__("s_095b148c");
extern const char sFormatCheckError[] __asm__("s_095b1494");
extern const char sFormatCorrupted[] __asm__("s_095b14b0");
extern const char sFormatIgnored[] __asm__("s_095b14d0");
extern const char sFormatUnknown[] __asm__("s_095b14f0");
extern const char sFormatNotFound[] __asm__("s_095b1514");

void CASWDLFileCopyManager::setCheckResult(const CHBString &device, const CHBList<CHBString> &versions,
                                           const CHBList<CASWDLCheckResult> &results, int isNew)
{
    CHBTrace trace(&traceFileCopyManager);
    if (!m_infos)
        hbAssertFailed(230, sSourceFile);
    if (isNew) {
        m_cachedDevices.append(device);
        m_cachedVersions.append(versions);
        m_cachedResults.append(results);
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    for (int i = 0; i < versions.count(); i++) {
        int found = 0;
        for (int j = 0; j < m_infos->count(); j++) {
            CASWDLFileCopyInfo &info = (*m_infos)[j];
            if (info.m_version) {
                if (trace.isEnabled(64))
                    trace.debug(sFormatCheckResult, isNew ? sEmpty : sCached, versions[i].c_str(), info.m_device.c_str(),
                                info.m_module.c_str(), device.c_str());
                const CHBString &version = versions[i];
                CSwdlString name(device + CHBString(sColon) + version);
                __asm__ volatile ("");
                __asm__ volatile ("");
                CASWDLDeviceVersions *deviceVersions = findDeviceVersions(name.toHBString());
                if (deviceVersions && dependsOn(info, device, versions[i])) {
                    if (deviceVersions->m_modules.isEmpty()
                        || deviceVersions->m_modules.find(CHBString(sComma) + info.m_module + CHBString(sComma))
                               != deviceVersions->m_modules.end()) {
                        if (trace.isEnabled(64))
                            trace.debug(sFormatDepends, device.c_str(), info.m_device.c_str(), info.m_module.c_str());
                        if (results[i] == CASWDLNotActivated) {
                            if (trace.isEnabled(64))
                                trace.debug(sFormatNotActivated, info.m_device.c_str(), info.m_module.c_str());
                            info.m_1ac = 8;
                        } else if (results[i] == CASWDLUpgrade) {
                            bool isNotFinalized = container->metaInfo()->hasKey(CSwdlString(sFinalizeKey))
                                                  && !container->finalizePath().isEmpty();
                            if (isNotFinalized) {
                                info.m_1ac = 0;
                                if (trace.isEnabled(64))
                                    trace.debug(sFormatNoFinalize, info.m_device.c_str(), info.m_module.c_str(), info.m_1ac,
                                                info.m_144, info.m_version);
                            } else {
                                info.m_1ac = isCopyNeeded(info) ? 0 : 1;
                            }
                            if (trace.isEnabled(64))
                                trace.debug(sFormatUpgrade, info.m_device.c_str(), info.m_module.c_str(), info.m_1ac, info.m_144,
                                            info.m_version);
                        } else if (results[i] == CASWDLNoUpdate) {
                            if (trace.isEnabled(64))
                                trace.debug(sFormatNoUpdate, info.m_device.c_str(), info.m_module.c_str());
                            info.m_1ac = 1;
                        } else if (results[i] == CASWDLDowngrade) {
                            info.m_1ac = isUpdate(info) ? 0 : 1;
                            if (trace.isEnabled(64))
                                trace.debug(sFormatDowngrade, info.m_device.c_str(), info.m_module.c_str(), info.m_1ac,
                                            info.m_144, info.m_version);
                        } else if (results[i] == CASWDLIncompatible) {
                            bool isNeeded = isCopyNeeded(info);
                            info.m_1ac = isNeeded ? 0 : 1;
                            if (trace.isEnabled(64))
                                trace.debug(sFormatIncompatible, info.m_device.c_str(), info.m_module.c_str(),
                                            isNeeded ? sYES : sNO);
                            CASWDownloadCtrlDataContainer::instance()->dependencies()->addInstalledRequirement(
                                info.m_device, CHBString(sRequiredName), CHBString(sRequiredValue));
                        } else if (results[i] == CASWDLCheckError) {
                            if (trace.isEnabled(64))
                                trace.debug(sFormatCheckError, info.m_device.c_str(), info.m_module.c_str());
                            info.m_1ac = 6;
                        } else if (results[i] == CASWDLCorrupted) {
                            if (trace.isEnabled(64))
                                trace.debug(sFormatCorrupted, info.m_device.c_str(), info.m_module.c_str());
                            info.m_1ac = 7;
                        } else if (results[i] == CASWDLIgnored) {
                            if (trace.isEnabled(64))
                                trace.debug(sFormatIgnored, info.m_device.c_str(), info.m_module.c_str());
                        } else {
                            hbAssertFailed(347, sSourceFile);
                            if (trace.isEnabled(64))
                                trace.debug(sFormatUnknown, info.m_device.c_str(), info.m_module.c_str());
                            info.m_1ac = 12;
                        }
                        found = 1;
                    }
                }
            }
        }
        if (!found) {
            if (trace.isEnabled(64))
                trace.debug(sFormatNotFound, device.c_str());
            setCheckModeOf(device, 11);
            break;
        }
    }
}
