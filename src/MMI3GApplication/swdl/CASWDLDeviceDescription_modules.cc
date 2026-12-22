/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZNK7CHBListI17CSwdlModuleStatusEixEi=0x086343fc */
#include "CASWDownloadCtrlDataContainer.h"

extern const char sCASWDLDeviceDescriptionCpp[] __asm__("s_095b3008");

static inline int isAffected(const int &hasFailed, const int &isFailed)
{
    return !hasFailed || isFailed;
}

void CSwdlDevice::reset(const CSwdlStringVector &failed)
{
    m_isExcluded = 0;
    m_updateState = 0;
    m_c0 = 0;
    int isFailed = failed.indexOf(name()) != -1;
    int hasFailed = failed.count() > 0;
    int count = m_modules.count();
    for (int i = 0; i < count; i++) {
        CSwdlModule &module = m_modules[i];
        if (module.m_isBootloaderCurrent == 0)
            module.m_isBootloaderCurrent = 1;
        if (module.m_isApplicationCurrent == 0)
            module.m_isApplicationCurrent = 1;
        if (isAffected(hasFailed, isFailed)) {
            if (module.m_targetBootloader != 0) {
                retryFailed(module, 0);
            } else {
                if (isInMetaInfo(module, 0))
                    hbAssertFailed(627, sCASWDLDeviceDescriptionCpp);
                module.m_isBootloaderCurrent = 3;
            }
            if (module.m_targetApplication != 0) {
                retryFailed(module, 1);
            } else {
                if (isInMetaInfo(module, 1))
                    hbAssertFailed(637, sCASWDLDeviceDescriptionCpp);
                module.m_isApplicationCurrent = 3;
            }
        }
        selectBootloader(module, 1);
    }
    updateState(1);
}

void CSwdlDevice::readVersions()
{
    unsigned char count = m_modules.count();
    for (unsigned char i = 0; i < count; i++)
        readVersions(m_modules[i], 0, 0, 0);
}

void CSwdlDevice::setStatus(const CSwdlDeviceStatus &status)
{
    for (int i = 0; i < m_modules.count(); i++) {
        const CSwdlModuleStatus &moduleStatus = status.m_modules[i];
        m_modules[i].setStatus(moduleStatus);
    }
    updateState(0);
}
