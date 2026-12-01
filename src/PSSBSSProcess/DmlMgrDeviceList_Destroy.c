/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Destroy(struct DmlMgrDeviceList **pp)
{
    register struct DmlMgrDeviceList *t __asm__ ("r4");
    int ret = 0;

    if (pp == 0 || (t = *pp) == 0)
        ret = 3;
    else {
        struct DmlMgrDeviceList *l = t;
        if (l->devices != 0)
            internStarRec_PAL_free(l->devices);
        internStarRec_PAL_free(l);
        *pp = 0;
    }
    return ret;
}
