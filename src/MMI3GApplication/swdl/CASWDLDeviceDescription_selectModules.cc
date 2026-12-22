/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-gcse -fno-omit-frame-pointer */
#include "CASWDownloadCtrlDataContainer.h"


void CSwdlDevice::selectModules()
{
    CSwdlModuleVector &modules = m_modules;
    int count = modules.count();
    for (int i = 0; i < count; i++) {
        CSwdlModule &module = modules[i];
        if (module.m_targetBootloader == 0) {
            if (module.m_bootloader != 0)
                module.m_isBootloaderCurrent = 3;
            else
                module.m_isBootloaderCurrent = 2;
        } else if (module.m_targetBootloader <= module.m_bootloader) {
            if (isBootloaderCheckForced(module))
                module.m_isBootloaderCurrent = 0;
            else if (isDowngradeSelected() && module.m_targetBootloader < module.m_bootloader)
                module.m_isBootloaderCurrent = 0;
            else
                module.m_isBootloaderCurrent = 1;
        } else if (isDowngradeSelected() && module.m_targetBootloader >= module.m_bootloader && module.m_bootloader != 0) {
            module.m_isBootloaderCurrent = 1;
        } else {
            module.m_isBootloaderCurrent = 0;
        }
        if (module.m_targetApplication == 0) {
            if (module.m_application != 0)
                module.m_isApplicationCurrent = 3;
            else
                module.m_isApplicationCurrent = 2;
        } else if (module.m_targetApplication <= module.m_application) {
            if (isApplicationCheckForced(module))
                module.m_isApplicationCurrent = 0;
            else if (isDowngradeSelected() && module.m_targetApplication < module.m_application)
                module.m_isApplicationCurrent = 0;
            else
                module.m_isApplicationCurrent = 1;
        } else if (isDowngradeSelected() && module.m_targetApplication >= module.m_application && module.m_application != 0) {
            module.m_isApplicationCurrent = 1;
        } else {
            module.m_isApplicationCurrent = 0;
        }
        selectBootloader(module, 1);
    }
    updateState(1);
}
