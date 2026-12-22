/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_GetDevParam(struct SAIPConfData *conf, int elem, const char **str, int *len)
{
    int ret = 1;
    const char *s = 0;
    int l = 0;

    if (conf == 0)
        ret = 5;
    else if (str == 0)
        ret = 4;
    else if (len == 0)
        ret = 4;
    else {
        *str = 0;
        *len = 0;
        if (ConfigMgr_GetValueString(conf->configMgr, conf->section->str, conf->key->str, &s, &l) != 0)
            ret = 6;
        if (ret == 1) {
            ret = SAIPConfData_GetListElem(elem, &s, &l);
            if (ret != 1) {
                ret = 1;
                *str = 0;
                *len = 0;
            } else {
                *str = s;
                *len = l;
            }
        }
    }
    return ret;
}

