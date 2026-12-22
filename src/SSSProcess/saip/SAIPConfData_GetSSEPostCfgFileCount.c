/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815ae88[];

int SAIPConfData_GetSSEPostCfgFileCount(struct SAIPConfData *conf, int *count)
{
    int err = 0;
    const char *str = 0;
    int ret = 1;
    int len = 0;
    const char *cur = 0;
    int n = 0;

    if (conf == 0)
        ret = 5;
    else if (count == 0)
        ret = 4;
    else {
        *count = 0;
        err = ConfigMgr_GetValueString(conf->configMgr, conf->section->str, s_0815ae88, &str, &len);
        if (err != 0) {
            if (err != 9)
                ret = 3;
        } else {
            do {
                cur = str;
                err = SAIPConfData_GetListElem(n, &cur, &len);
                if (err == 1)
                    n++;
                else {
                    len = 0;
                    if (err != 3)
                        ret = err;
                }
            } while (err == 1);
            *count = n;
        }
    }
    return ret;
}

