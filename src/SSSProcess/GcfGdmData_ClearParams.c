/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

void internStarRec_PAL_free(void *p);

int GcfGdmData_ClearParams(struct GdmData *d) __asm__("FUN_0804d9c0");

int GcfGdmData_ClearParams(struct GdmData *d)
{
    int ret = 0;

    if (d == 0 || d->params == 0) {
        ret = 1;
    } else {
        if (d->params->f0 != 0) {
            internStarRec_PAL_free(d->params->f0);
            d->params->f0 = 0;
        }
        if (d->params->f4 != 0) {
            internStarRec_PAL_free(d->params->f4);
            d->params->f4 = 0;
        }
        if (d->params->f8 != 0) {
            internStarRec_PAL_free(d->params->f8);
            d->params->f8 = 0;
        }
        if (d->params->f12 != 0) {
            internStarRec_PAL_free(d->params->f12);
            d->params->f12 = 0;
        }
        if (d->params->f16 != 0) {
            internStarRec_PAL_free(d->params->f16);
            d->params->f16 = 0;
        }
        if (d->params->f20 != 0) {
            internStarRec_PAL_free(d->params->f20);
            d->params->f20 = 0;
        }
        d->params->f24 = 0;
        d->params->f28 = 0;
        d->params->timeout = 0;
    }
    return ret;
}
