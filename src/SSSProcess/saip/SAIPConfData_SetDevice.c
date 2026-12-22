/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815af18[], s_0815af20[], s_0815af28[], s_0815af30[];

int SAIPConfData_SetDevice(struct SAIPConfData *conf, int devNo, unsigned int devType)
{
    int ret = 1;
    const char *prefix = 0;

    if (conf == 0) {
        ret = 5;
    } else {
        switch (devType) {
        case 0:
            prefix = s_0815af18;
            break;
        case 1:
            prefix = s_0815af20;
            break;
        case 2:
            prefix = s_0815af28;
            break;
        default:
            ret = 3;
            break;
        }
        if (ret == 1) {
            if (dynstring_reset(conf->key) != 0 || dynstring_append(conf->key, prefix) != 0) {
                ret = 3;
            } else if (dynstring_append(conf->key, s_0815af30, devNo + 1) != 0) {
                ret = 3;
            } else {
                conf->devNo = devNo;
                conf->devType = devType;
            }
        }
    }
    return ret;
}
