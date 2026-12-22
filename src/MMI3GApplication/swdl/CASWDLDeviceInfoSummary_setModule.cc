/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN7CHBListI9CHBStringEixEi=0x080643b4 */
#include "CASWDLDeviceInfoSummary.h"

extern const char sText[] __asm__("s_095b23a8");

void CASWDLDeviceInfoSummary::requestSetModule(const unsigned char &index)
{
    if (m_device.isEmpty()) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->deviceAccess().setSelectedFile(0);
        container->selectModule(index);
        m_module = sText;
    } else {
        m_module = m_copyModules[index];
    }
}
