/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_GetModeType(struct Saip *saip, const char *mode, unsigned int *type)
{
    int ret = 1;

    if (saip == 0)
        ret = 5;
    else if (type == 0)
        ret = 4;
    else if (StarRec_PAL_strcmp(mode, saip->idleMode) == 0)
        *type = 1;
    else
        ret = SAIPConfData_GetModeType(saip->confData, mode, type);
    return ret;
}
