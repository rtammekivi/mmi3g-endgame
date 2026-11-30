/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_Acquire(struct DmlMgrDeviceList *l, const char *addr, struct DmlMgrDevice **out)
{
    int ret = 0;
    unsigned int idx = 0;
    unsigned int best;
    unsigned int max;

    *out = 0;
    if (l == 0)
        ret = 3;
    else if (addr == 0)
        ret = 3;
    else if (DmlMgrDeviceList_Find(l, addr, &idx) == 0) {
        l->devices[idx].age = 0;
        *out = &l->devices[idx];
    } else {
        for (idx = 0; idx < l->count && l->devices[idx].nModels != 0; idx++)
            ;
        if (idx < l->count) {
            StarRec_PAL_memset(l->devices[idx].addr, 0, sizeof(l->devices[idx].addr));
            StarRec_PAL_strcpy(l->devices[idx].addr, addr);
            l->devices[idx].age = 0;
            *out = &l->devices[idx];
        } else {
            best = l->count;
            max = 0;
            for (idx = 0; idx < l->count; idx++) {
                if (l->devices[idx].age > max) {
                    best = idx;
                    max = l->devices[idx].age;
                }
            }
            if (best < l->count) {
                DmlMgrDeviceList_InitDevice(&l->devices[best]);
                StarRec_PAL_strcpy(l->devices[best].addr, addr);
                *out = &l->devices[best];
            } else
                ret = 4;
        }
    }
    return ret;
}
