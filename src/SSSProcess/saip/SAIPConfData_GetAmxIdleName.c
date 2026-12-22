/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815af50[], s_0815af84[];

int SAIPConfData_GetAmxIdleName(struct SAIPConfData *conf, char **name)
{
    int ret = 1;
    const char *str = 0;
    int len = 0;

    if (conf == 0)
        ret = 5;
    else if (name == 0)
        ret = 4;
    else if (ConfigMgr_GetValueString(conf->configMgr, s_0815af50, s_0815af84, &str, &len) != 0)
        ret = 6;
    else {
        *name = internStarRec_PAL_calloc(len + 1, 1);
        if (*name == 0)
            ret = 2;
        else
            StarRec_PAL_memcpy(*name, str, len);
    }
    return ret;
}
