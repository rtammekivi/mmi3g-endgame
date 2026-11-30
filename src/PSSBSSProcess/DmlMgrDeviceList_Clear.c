/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Clear(struct DmlMgrDeviceList *l)
{
    int ret = 0;
    unsigned int i;

    if (l == 0)
        ret = 3;
    else {
        for (i = 0; i < l->count; i++)
            DmlMgrDeviceList_InitDevice(&l->devices[i]);
    }
    return ret;
}
