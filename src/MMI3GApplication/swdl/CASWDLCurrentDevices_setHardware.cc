/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-cse-skip-blocks -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLCurrentDevices.h"

extern const char sEmpty[] __asm__("s_095b3268");

void CASWDLCurrentDevices::setHardware(unsigned id, char hardware, int isNotified)
{
    CSwdlLock lock(m_mutex);
    int i = m_hardware.find(id);
    if (i == -1 || hardware != m_hardware.valueAt(i)) {
        m_hardware.set(id, hardware);
        if (isNotified)
            CASWDownloadCtrlDataContainer::instance()->mmiControl()->notify(5, id, sEmpty, 0);
    }
}
