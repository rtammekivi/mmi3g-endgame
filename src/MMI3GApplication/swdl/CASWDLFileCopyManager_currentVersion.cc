/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN7CHBListI20CASWDLDeviceVersionsEixEi=0x0860ebac _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CASWDLFileCopyManager.h"

extern const char sEmpty[] __asm__("s_095b0a00");

CHBString CASWDLFileCopyManager::currentVersion()
{
    CASWDLFileCopyInfoVector &infos = *m_infos;
    for (int i = 0; i < infos.count(); i++) {
        if (m_currentDevice == infos[i].m_device)
            return infos[i].m_1c;
    }
    return CHBString(sEmpty);
}

CASWDLDeviceVersions *CASWDLFileCopyManager::findDeviceVersions(const CHBString &device)
{
    for (int i = 0; i < m_deviceVersions.count(); i++) {
        if (device == m_deviceVersions[i].m_device)
            return &m_deviceVersions[i];
    }
    return 0;
}

void CASWDLFileCopyManager::updateCheckMode(CASWDLFileCopyInfo &info)
{
    if (!areDependenciesPresent(info)) {
        info.m_1ac = 3;
    } else if (isCopyNeeded(info)) {
        info.m_1ac = 0;
        if (info.m_144 == 0)
            select(info);
    } else if (info.m_1ac != 3) {
        info.m_1ac = 1;
    }
}
