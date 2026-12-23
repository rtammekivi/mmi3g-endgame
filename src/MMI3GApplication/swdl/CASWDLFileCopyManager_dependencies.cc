/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"

template <> void CHBList<int>::resize(int n, const int &fill);
template <> void CHBList<int>::append(const int &value);

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
CSwdlString withoutDoubleSlashes(const CSwdlString &path) __asm__("FUN_0863bc5c");

extern const char sBackslash[] __asm__("s_095b0b70");
extern const char sSlash[] __asm__("s_095b0b94");
extern const char sFormatInt[] __asm__("s_095b0cec");
extern const char sConfigCheckPath[] __asm__("s_095b122c");
extern const char sConfigFinalizePath[] __asm__("s_095b123c");
extern const char sConfigComponent[] __asm__("s_095b1250");
extern const char sPacketName[] __asm__("s_095b1260");
extern const char sIncludeModules[] __asm__("s_095b126c");
extern const char sDomain[] __asm__("s_095b127c");
extern const char sDomainState[] __asm__("s_095b1284");
extern const char sInstalledVersion[] __asm__("s_095b1290");
extern const char sInstalledComponent[] __asm__("s_095b12a4");
extern const char sRequiredComponent[] __asm__("s_095b12b8");
extern const char sRequiredVersion[] __asm__("s_095b12cc");

void CASWDLFileCopyManager::readDependencies(CASWDLFileCopyInfo &info, int section)
{
    info.m_dependsDevices.clear();
    info.m_dependsVersions.clear();
    info.m_40.clear();
    info.m_50.clear();
    info.m_60.clear();
    info.m_70.resize(0, 0);
    info.m_80.resize(0, 0);
    info.m_a0.clear();
    info.m_90.clear();
    info.m_b0.clear();
    info.m_c0.clear();
    info.m_d0.clear();
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    const CSwdlMetaInfo *metaInfo = container->metaInfo();
    CSwdlString mediumPath = container->mediumPath();
    unsigned char index = 1;
    CSwdlString component;
    CSwdlString installedVersion;
    CSwdlString installedComponent;
    CSwdlString ownComponent;
    CSwdlString requiredComponent;
    CSwdlString requiredVersion;
    do {
        CSwdlString deviceName = deviceSection(info);
        CSwdlString checkPath = metaInfo->value(deviceName, indexedKey(CSwdlString(sConfigCheckPath), index));
        CSwdlString finalizePath = metaInfo->value(deviceName, indexedKey(CSwdlString(sConfigFinalizePath), index));
        component = metaInfo->value(deviceName, indexedKey(CSwdlString(sConfigComponent), index));
        CSwdlString packetName = metaInfo->value(deviceName, indexedKey(CSwdlString(sPacketName), index));
        CSwdlString includeModules = metaInfo->value(deviceName, indexedKey(CSwdlString(sIncludeModules), index));
        CSwdlString domain = metaInfo->value(deviceName, indexedKey(CSwdlString(sDomain), index));
        CSwdlString domainState = metaInfo->value(deviceName, indexedKey(CSwdlString(sDomainState), index));
        installedVersion = metaInfo->value(section, indexedKey(CSwdlString(sInstalledVersion), index));
        installedComponent = metaInfo->value(section, indexedKey(CSwdlString(sInstalledComponent), index));
        if (!installedComponent.isEmpty() && !installedVersion.isEmpty()) {
            info.m_installed.append(installedComponent.toHBString());
            info.m_installedVersions.append(installedVersion.toHBString());
        }
        ownComponent = CSwdlString(info.m_device + CHBString(sBackslash) + info.m_module);
        requiredComponent = metaInfo->value(section, indexedKey(CSwdlString(sRequiredComponent), index));
        requiredVersion = metaInfo->value(section, indexedKey(CSwdlString(sRequiredVersion), index));
        if (!ownComponent.isEmpty() && !requiredComponent.isEmpty() && !requiredVersion.isEmpty()) {
            info.m_100.append(ownComponent.toHBString());
            info.m_requiredComponents.append(requiredComponent.toHBString());
            info.m_requiredVersions.append(requiredVersion.toHBString());
        }
        int domainValue = -1;
        int domainStateValue = -1;
        if (!domain.isEmpty())
            scanText(domain.c_str(), sFormatInt, &domainValue);
        if (!domainState.isEmpty())
            scanText(domainState.c_str(), sFormatInt, &domainStateValue);
        if (!component.isEmpty()
            && ((!packetName.isEmpty() && !checkPath.isEmpty() && !finalizePath.isEmpty())
                || (packetName.isEmpty() && checkPath.isEmpty() && finalizePath.isEmpty()))) {
            CSwdlString path;
            CSwdlString unused;
            if (!checkPath.isEmpty()) {
                path = mediumPath + CSwdlString(sSlash) + checkPath;
                path = withoutDoubleSlashes(path);
            }
            info.m_dependsDevices.append(component.toHBString());
            info.m_dependsVersions.append(packetName.toHBString());
            info.m_40.append(includeModules.toHBString());
            info.m_50.append(path.toHBString());
            info.m_60.append(finalizePath.toHBString());
            info.m_70.append(domainValue);
            info.m_80.append(domainStateValue);
        }
        index++;
    } while (!component.isEmpty());
}
