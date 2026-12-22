/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLCurrentDevices.h"

int CASWDLCurrentDevices::defaultMode(unsigned id) const
{
    CSwdlLock lock(m_mutex);
    int i = m_modes.find(id);
    if (i == -1) {
        int mode;
        if (m_defaultMode == 0)
            mode = 0;
        else
            mode = 1;
        return mode;
    }
    return m_modes.valueAt(i);
}
