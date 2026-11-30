/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_FreeModel(struct DmlMgrDevice *d, struct DmlMgrModel **out)
{
    unsigned int i = 0;
    int ret = 5;

    *out = 0;
    if (d == 0)
        ret = 3;
    else {
        for (i = 0; i < 8; i++) {
            if (StarRec_PAL_strlen(d->models[i].name) == 0) {
                *out = &d->models[i];
                ret = 0;
                i = 8;
            }
        }
    }
    return ret;
}
