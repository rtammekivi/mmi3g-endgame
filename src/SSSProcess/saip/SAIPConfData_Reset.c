/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_Reset(struct SAIPConfData *conf)
{
    int ret = 1;

    if (conf == 0)
        ret = 4;
    else {
        if (conf->section != 0) {
            if (dynstring_reset(conf->section) != 0)
                ret = 3;
        }
        if (conf->key != 0) {
            if (dynstring_reset(conf->key) != 0)
                ret = 3;
        }
        conf->devType = 0;
        conf->devNo = 0;
        conf->f24 = 0;
    }
    return ret;
}
