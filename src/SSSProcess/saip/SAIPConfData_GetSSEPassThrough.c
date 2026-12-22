/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aeec[];

int SAIPConfData_GetSSEPassThrough(struct SAIPConfData *conf, int *value)
{
    int ret = 1;

    if (conf == 0)
        ret = 5;
    else if (value == 0)
        ret = 4;
    else {
        *value = 0;
        if (ConfigMgr_GetValueIntegerElemDef(conf->configMgr, conf->section->str, s_0815aeec, 0, 0, 2, 0, value) != 0)
            ret = 6;
    }
    return ret;
}

