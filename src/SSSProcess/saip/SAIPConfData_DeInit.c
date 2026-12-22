/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_DeInit(struct SAIPConfData **conf)
{
    int ret = 1;

    if (conf == 0)
        ret = 4;
    else if (*conf != 0) {
        ret = SAIPConfData_Reset(*conf);
        if ((*conf)->key != 0) {
            if (dynstring_deInit(&(*conf)->key) != 0)
                ret = 3;
        }
        if ((*conf)->section != 0) {
            if (dynstring_deInit(&(*conf)->section) != 0)
                ret = 3;
        }
        internStarRec_PAL_free(*conf);
        *conf = 0;
    }
    return ret;
}
