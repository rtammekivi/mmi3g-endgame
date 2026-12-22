/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CPNavUpdateCtrl.h"

void CPNavDBChecker::unmountAll()
{
    if (m_mountedDevices.count()) {
        for (int i = m_mountedDevices.count() - 1; i >= 0; i--)
            unmount(i);
        startSisTimer(90000);
    }
}
