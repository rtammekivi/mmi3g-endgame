/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int btmgr_isDiscoverable(void)
{
    if (btmgr.scanMode == 0 && ((btmgr.connectable & 1) || (btmgr.discoverable & 1)))
        return 1;
    return 0;
}
