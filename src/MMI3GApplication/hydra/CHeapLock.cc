/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockD1Ev=0x080b8b88 */
#include "CHeapLock.h"

CHeapLock::~CHeapLock()
{
    while (m_count > 0)
        unlock();
    m_mutex = 0;
}
