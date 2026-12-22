/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aecc[];

int SAIPConfData_GetWindowing(struct SAIPConfData *conf, int *value)
{
    int ret = 1;

    if (conf == 0)
        ret = 5;
    else if (value == 0)
        ret = 4;
    else {
        if (ConfigMgr_GetValueIntegerElemDef(conf->configMgr, conf->section->str, s_0815aecc, 0, 1, 1000, 10,
                                             value) != 0)
            ret = 6;
    }
    return ret;
}

