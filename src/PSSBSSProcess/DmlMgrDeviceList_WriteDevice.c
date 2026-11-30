/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_WriteDevice(struct DmlMgrDevice *d, void *fp)
{
    int ret = 0;
    unsigned int i;

    if (d == 0)
        ret = 3;
    else if (fp == 0)
        ret = 3;
    else {
        if (StarRec_PAL_fwrite(d->addr, 17, 1, fp) != 1)
            ret = 1;
        if (ret != 1) {
            if (StarRec_PAL_fwrite(&d->age, 4, 1, fp) != 1)
                ret = 1;
        }
        if (ret != 1) {
            if (StarRec_PAL_fwrite(&d->nModels, 4, 1, fp) != 1)
                ret = 1;
        }
        for (i = 0; ret != 1 && i < d->nModels; i++) {
            if (StarRec_PAL_strlen(d->models[i].name) != 0) {
                ret = DmlMgrDeviceList_WriteString(d->models[i].name, fp);
                if (ret != 1)
                    ret = DmlMgrDeviceList_WriteString(d->models[i].info.vendor, fp);
                if (ret != 1)
                    ret = DmlMgrDeviceList_WriteString(d->models[i].info.model, fp);
                if (ret != 1)
                    ret = DmlMgrDeviceList_WriteString(d->models[i].info.version, fp);
            }
        }
        if (ret != 1) {
            if (StarRec_PAL_fwrite(&d->nServices, 4, 1, fp) != 1)
                ret = 1;
        }
        for (i = 0; ret != 1 && i < d->nServices; i++)
            ret = DmlMgrDeviceList_WriteString(d->services[i], fp);
    }
    return ret;
}
