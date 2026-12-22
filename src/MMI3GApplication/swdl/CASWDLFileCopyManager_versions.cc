/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CASWDLFileCopyManager.h"
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sDependsEntryOnPacketVsVs[] __asm__("s_095b0d74");
extern const char sDependsEntryOnPacketTrue[] __asm__("s_095b0d9c");
extern const char sDependsEntryOnPacketFalse[] __asm__("s_095b0db8");
extern const char sAudiInfoFile[] __asm__("s_095b0f44");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");
int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");
char *copyText(char *to, const char *from) __asm__("FUN_08048cd0");
int bootDeviceOf(const CSwdlString &device, const CSwdlString &module) __asm__("FUN_0860b558");

int CASWDLFileCopyManager::dependsOn(const CASWDLFileCopyInfo &info, const CHBString &device, const CHBString &version)
{
    CHBTrace trace(&traceFileCopyManager);
    if (info.m_dependsDevices.count() != info.m_dependsVersions.count())
        hbAssertFailed(2327, sSourceFile);
    for (int i = 0; i < info.m_dependsDevices.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sDependsEntryOnPacketVsVs, device.c_str(), info.m_dependsDevices[i].c_str(), version.c_str(), info.m_dependsVersions[i].c_str());
        if (device == info.m_dependsDevices[i] && version == info.m_dependsVersions[i]) {
            trace.info(sDependsEntryOnPacketTrue);
            return 1;
        }
    }
    trace.info(sDependsEntryOnPacketFalse);
    return 0;
}

int CASWDLFileCopyManager::areDependenciesPresent(const CASWDLFileCopyInfo &info)
{
    for (int i = 0; i < info.m_dependsDevices.count(); i++) {
        if (indexOf(m_presentDevices, info.m_dependsDevices[i]) == -1)
            return 0;
    }
    return 1;
}

int CASWDLFileCopyManager::contains(const CASWDLFileCopyInfo &info)
{
    for (int i = 0; i < m_infos->count(); i++) {
        if ((*m_infos)[i].m_device == info.m_device && (*m_infos)[i].m_module == info.m_module && (*m_infos)[i].m_18 == info.m_18)
            return 1;
    }
    return 0;
}

void CASWDLFileCopyManager::exportDependencies()
{
    int k;
    if (!m_infos)
        hbAssertFailed(1213, sSourceFile);
    CASWDLDependencyContainer *dependencies = CASWDownloadCtrlDataContainer::instance()->dependencies();
    for (int i = 0; i < m_infos->count(); i++) {
        CASWDLFileCopyInfo &info = (*m_infos)[i];
        if (info.m_a0.count() != info.m_90.count())
            hbAssertFailed(1222, sSourceFile);
        for (k = 0; k < info.m_90.count(); k++) {
            const CHBString &version = info.m_90[k];
            dependencies->addAvailable(info.m_a0[k], version);
        }
        if (info.m_b0.count() != info.m_c0.count() || info.m_b0.count() != info.m_d0.count())
            hbAssertFailed(1231, sSourceFile);
        for (k = 0; k < info.m_b0.count(); k++) {
            const CHBString &version = info.m_d0[k];
            const CHBString &component = info.m_c0[k];
            dependencies->addAvailableRequirement(info.m_b0[k], component, version);
        }
        if (info.m_1ac == 0) {
            if (info.m_installed.count() != info.m_installedVersions.count())
                hbAssertFailed(1241, sSourceFile);
            for (k = 0; k < info.m_installedVersions.count(); k++) {
                const CHBString &version = info.m_installedVersions[k];
                dependencies->addInstalled(info.m_installed[k], version);
            }
            if (info.m_100.count() != info.m_requiredComponents.count() || info.m_100.count() != info.m_requiredVersions.count())
                hbAssertFailed(1250, sSourceFile);
            for (k = 0; k < info.m_100.count(); k++) {
                const CHBString &version = info.m_requiredVersions[k];
                const CHBString &component = info.m_requiredComponents[k];
                dependencies->addInstalledRequirement(info.m_100[k], component, version);
            }
        }
    }
}

int CASWDLFileCopyManager::hasImported(const CHBString &device)
{
    if (!m_infos)
        hbAssertFailed(1025, sSourceFile);
    for (int i = 0; i < m_infos->count(); i++) {
        if (device == (*m_infos)[i].m_device && (*m_infos)[i].m_138)
            return 1;
    }
    return 0;
}

int CASWDLFileCopyManager::hasUpdates(const CHBString &device)
{
    if (!m_infos)
        hbAssertFailed(1009, sSourceFile);
    for (int i = 0; i < m_infos->count(); i++) {
        if (device == (*m_infos)[i].m_device && (*m_infos)[i].m_1ac == 0)
            return 1;
    }
    return 0;
}

unsigned char CASWDLFileCopyManager::currentVersionIndex()
{
    CASWDLFileCopyInfoVector &infos = *m_infos;
    for (int i = 0; i < infos.count(); i++) {
        if (m_currentDevice == infos[i].m_device)
            return indexOf(m_versions, infos[i].m_1c);
    }
    return 0;
}

void CASWDLFileCopyManager::setVersion(const CHBString &device, const CHBString &version)
{
    if (!m_infos)
        hbAssertFailed(806, sSourceFile);
    CASWDLFileCopyInfoVector &infos = *m_infos;
    for (int i = 0; i < infos.count(); i++) {
        if (device == infos[i].m_device && infos[i].m_module != CHBString(sAudiInfoFile))
            infos[i].m_1c = version;
    }
}

void CASWDLFileCopyManager::selectVersion(int index, const CHBString &version)
{
    if (!m_infos)
        hbAssertFailed(764, sSourceFile);
    CASWDLFileCopyInfoVector &infos = *m_infos;
    for (int i = 0; i < infos.count(); i++) {
        if (m_currentDevice == infos[i].m_device && infos[i].m_module != CHBString(sAudiInfoFile)) {
            bool useSelected = version.length() == 0;
            if (useSelected) {
                const CHBString &selected = m_versions[index];
                infos[i].m_1c = selected;
                const CHBString &installed = infos[i].m_18;
                if (infos[i].m_1c == installed)
                    infos[i].m_1ac = 0;
                else
                    infos[i].m_1ac = 1;
            } else {
                infos[i].m_1c = version;
            }
        }
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    container->dependencies()->clear();
    container->updateCompatibilityInfo();
}

void CASWDLFileCopyManager::toggle(int index)
{
    if (!m_infos)
        hbAssertFailed(748, sSourceFile);
    CASWDLFileCopyInfo &info = (*m_infos)[index];
    if (info.m_1ac == 0)
        info.m_1ac = 1;
    else if (info.m_1ac != 3)
        info.m_1ac = 0;
}

void CASWDLFileCopyManager::setCheckModeOf(const CHBString &device, int mode)
{
    for (int i = 0; i < m_infos->count(); i++) {
        CASWDLFileCopyInfo &info = (*m_infos)[i];
        if (indexOf(info.m_dependsDevices, device) != -1)
            info.m_1ac = mode;
    }
}

void CASWDLFileCopyManager::select(const CASWDLFileCopyInfo &info)
{
    m_selected.append(selectionKey(info));
}

