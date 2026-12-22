/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815ae98[];

int SAIPConfData_GetSSEAdaptSwitch(struct SAIPConfData *conf, int *value)
{
    int ret = 1;

    if (conf == 0)
        ret = 5;
    else if (value == 0)
        ret = 4;
    else {
        if (ConfigMgr_GetValueIntegerElemDef(conf->configMgr, conf->section->str, s_0815ae98, 0, 0, 1, 1, value) != 0)
            ret = 6;
    }
    return ret;
}

