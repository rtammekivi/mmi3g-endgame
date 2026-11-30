/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_ReadDevice(struct DmlMgrDevice *d, void *fp)
{
    int ret = 0;
    unsigned int i;

    if (d == 0)
        ret = 3;
    else if (fp == 0)
        ret = 3;
    else {
        StarRec_PAL_memset(d->addr, 0, sizeof(d->addr));
        if (StarRec_PAL_fread(d->addr, 17, 1, fp) != 1)
            ret = 1;
        if (ret != 1) {
            if (StarRec_PAL_fread(&d->age, 4, 1, fp) != 1)
                ret = 1;
        }
        if (ret != 1) {
            if (StarRec_PAL_fread(&d->nModels, 4, 1, fp) != 1)
                ret = 1;
        }
        for (i = 0; ret != 1 && i < d->nModels; i++) {
            StarRec_PAL_memset(d->models[i].name, 0, sizeof(d->models[i].name));
            ret = DmlMgrDeviceList_ReadString(d->models[i].name, fp);
            if (ret != 1) {
                StarRec_PAL_memset(d->models[i].info.vendor, 0, sizeof(d->models[i].info.vendor));
                ret = DmlMgrDeviceList_ReadString(d->models[i].info.vendor, fp);
            }
            if (ret != 1) {
                StarRec_PAL_memset(d->models[i].info.model, 0, sizeof(d->models[i].info.model));
                ret = DmlMgrDeviceList_ReadString(d->models[i].info.model, fp);
            }
            if (ret != 1) {
                StarRec_PAL_memset(d->models[i].info.version, 0, sizeof(d->models[i].info.version));
                ret = DmlMgrDeviceList_ReadString(d->models[i].info.version, fp);
            }
        }
        if (ret != 1) {
            if (StarRec_PAL_fread(&d->nServices, 4, 1, fp) != 1)
                ret = 1;
        }
        for (i = 0; ret != 1 && i < d->nServices; i++) {
            StarRec_PAL_memset(d->services[i], 0, sizeof(d->services[i]));
            ret = DmlMgrDeviceList_ReadString(d->services[i], fp);
        }
    }
    return ret;
}
