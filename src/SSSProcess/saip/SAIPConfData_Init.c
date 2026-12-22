/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPConfData_Init(struct SAIPConfData **out, void *configMgr, struct SaipModeList *modeList, const char *instName)
{
    int ret = 1;
    struct SAIPConfData *conf = 0;

    if (out == 0)
        ret = 4;
    else if (configMgr == 0)
        ret = 4;
    else if (instName == 0)
        ret = 4;
    else {
        conf = internStarRec_PAL_calloc(1, sizeof(*conf));
        if (conf == 0)
            ret = 2;
        else if (dynstring_init(&conf->section) != 0 || dynstring_init(&conf->key) != 0)
            ret = 3;
        else {
            conf->configMgr = configMgr;
            conf->modeList = modeList;
            conf->devType = 0;
            conf->f24 = 0;
            conf->instName = instName;
            *out = conf;
        }
        if (ret != 1)
            SAIPConfData_DeInit(&conf);
    }
    return ret;
}
