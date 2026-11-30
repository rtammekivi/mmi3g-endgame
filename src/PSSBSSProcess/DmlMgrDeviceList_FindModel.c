/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_FindModel(struct DmlMgrDevice *d, const char *name, struct DmlMgrModelInfo **out)
{
    int ret = 8;
    unsigned int i = 0;

    if (d == 0)
        ret = 3;
    else if (name == 0)
        ret = 3;
    else if (out == 0)
        ret = 3;
    else {
        *out = 0;
        for (i = 0; i < 8; i++) {
            if (StarRec_PAL_strcmp(d->models[i].name, name) == 0) {
                *out = &d->models[i].info;
                ret = 0;
                i = 8;
            }
        }
    }
    return ret;
}
