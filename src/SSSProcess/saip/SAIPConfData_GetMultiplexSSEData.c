/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aed8[];

int SAIPConfData_GetMultiplexSSEData(struct SAIPConfData *conf, int *value)
{
    int ret = 1;
    int val = 0;

    if (conf == 0)
        ret = 5;
    else if (value == 0)
        ret = 4;
    else {
        *value = 0;
        if (ConfigMgr_GetValueIntegerElemDef(conf->configMgr, conf->section->str, s_0815aed8, 0, 0, 1, 0, &val) != 0)
            ret = 6;
        else if (val != 0)
            *value = 1;
        else
            *value = 0;
    }
    return ret;
}
