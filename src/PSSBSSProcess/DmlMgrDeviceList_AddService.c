/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_AddService(struct DmlMgrDevice *d, const char *svc)
{
    unsigned int i = 0;
    int found = 0;
    unsigned int slot;
    int ret = 6;

    if (d == 0)
        ret = 3;
    else if (svc == 0)
        ret = 3;
    else {
        slot = 8;
        for (; i < 8; i++) {
            if (slot == 8) {
                if (StarRec_PAL_strlen(d->services[i]) == 0)
                    slot = i;
            }
            if (StarRec_PAL_strcmp(d->services[i], svc) == 0) {
                found = 1;
                ret = 0;
                i = 8;
            }
        }
        if (found != 1) {
            if (slot <= 7) {
                StarRec_PAL_memset(d->services[slot], 0, sizeof(d->services[slot]));
                ret = 0;
                StarRec_PAL_strcpy(d->services[slot], svc);
                d->nServices++;
            }
        }
    }
    return ret;
}
