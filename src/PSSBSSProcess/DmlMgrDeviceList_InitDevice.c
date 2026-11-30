/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

extern const char dml_vendorUndefined[] __asm__("s_08240704");
extern const char dml_modelUndefined[] __asm__("s_0824071c");
extern const char dml_versionUndefined[] __asm__("s_08240730");

int DmlMgrDeviceList_InitDevice(struct DmlMgrDevice *d)
{
    int ret = 0;
    unsigned int i;

    if (d == 0)
        ret = 3;
    else {
        StarRec_PAL_memset(d->addr, 0, sizeof(d->addr));
        d->age = 0;
        d->nModels = 0;
        for (i = 0; i < 8; i++) {
            StarRec_PAL_memset(&d->models[i], 0, sizeof(struct DmlMgrModel));
            StarRec_PAL_strcpy(d->models[i].info.vendor, dml_vendorUndefined);
            StarRec_PAL_strcpy(d->models[i].info.model, dml_modelUndefined);
            StarRec_PAL_strcpy(d->models[i].info.version, dml_versionUndefined);
        }
        d->nServices = i = 0;
        StarRec_PAL_memset(d->services, 0, sizeof(d->services));
    }
    return ret;
}
