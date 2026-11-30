/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Remove(struct DmlMgrDeviceList *l, const char *addr)
{
    int ret = 0;
    unsigned int idx = 0;

    if (l == 0)
        ret = 3;
    else if (addr == 0)
        ret = 3;
    else {
        ret = DmlMgrDeviceList_Find(l, addr, &idx);
        if (ret == 0)
            DmlMgrDeviceList_InitDevice(&l->devices[idx]);
    }
    return ret;
}
