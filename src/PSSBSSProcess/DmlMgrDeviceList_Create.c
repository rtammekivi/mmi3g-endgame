/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

extern const char dml_version[] __asm__("s_08240748");

int DmlMgrDeviceList_Create(struct DmlMgrDeviceList **pp, unsigned int n)
{
    int ret = 0;
    struct DmlMgrDeviceList *l = 0;

    if (pp == 0)
        ret = 3;
    else if (n == 0)
        ret = 3;
    else if (*pp != 0)
        ret = 3;
    else {
        l = internStarRec_PAL_calloc(1, sizeof(struct DmlMgrDeviceList));
        if (l == 0)
            ret = 2;
        else {
            StarRec_PAL_strcpy(l->name, dml_version);
            l->count = n;
            l->devices = internStarRec_PAL_calloc(n, sizeof(struct DmlMgrDevice));
            if (l->devices == 0)
                ret = 2;
            else
                ret = DmlMgrDeviceList_Clear(l);
        }
        if (ret != 0)
            DmlMgrDeviceList_Destroy(&l);
        *pp = l;
    }
    return ret;
}
