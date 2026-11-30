/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Find(struct DmlMgrDeviceList *l, const char *addr, unsigned int *idx)
{
    unsigned int i = 0;
    int ret = 7;

    if (l == 0)
        ret = 3;
    else if (addr == 0)
        ret = 3;
    else if (idx == 0)
        ret = 3;
    else {
        for (i = 0; i < l->count; i++) {
            if (StarRec_PAL_strcmp(l->devices[i].addr, addr) == 0) {
                *idx = i;
                ret = 0;
                i = l->count;
            }
        }
    }
    return ret;
}
