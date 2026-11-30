/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Get(struct DmlMgrDeviceList *l, const char *addr, struct DmlMgrDevice **out)
{
    int ret = 0;
    unsigned int idx = 0;

    if (l == 0)
        ret = 3;
    else if (addr == 0)
        ret = 3;
    else if (out == 0)
        ret = 3;
    else {
        *out = 0;
        ret = DmlMgrDeviceList_Find(l, addr, &idx);
        if (ret == 0)
            *out = &l->devices[idx];
        else
            ret = 7;
    }
    return ret;
}
