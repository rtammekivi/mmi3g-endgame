/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815af34[];

int SAIPConfData_GetChannelCtrlParam1(struct SAIPConfData *conf, int *value)
{
    int ret = 1;
    const char *str = 0;
    int len = 0;
    int val = 0;

    if (conf == 0)
        ret = 5;
    else if (value == 0)
        ret = 4;
    else {
        *value = 0;
        if (ConfigMgr_GetValueString(conf->configMgr, conf->section->str, s_0815af34, &str, &len) != 0)
            ret = 6;
        if (ret == 1 && str != 0) {
            ret = SAIPConfData_GetListElem(1, &str, &len);
            if (ret != 1)
                ret = 6;
            else {
                if (strtoi(str, len, &val) != 1)
                    ret = 3;
                *value = val;
            }
        }
    }
    return ret;
}

