/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aefc[], s_0815af08[], s_0815af14[];

int SAIPConfData_SetDevPrefixKey(struct SAIPConfData *conf, int no, char **id)
{
    const char *str = 0;
    int len = 0;
    int ret = 1;
    int done = 0;

    if (conf == 0) {
        ret = 5;
    } else if (id == 0) {
        ret = 4;
    } else {
        *id = 0;
        if (ConfigMgr_GetValueString(conf->configMgr, conf->section->str, s_0815aefc, &str, &len) != 0)
            ret = 6;
        if (ret == 1 && (ret = SAIPConfData_GetListElem(no, &str, &len)) != 1) {
            ret = 1;
            done = 1;
        }
        if (ret == 1 && !done) {
            *id = internStarRec_PAL_calloc(len + 1, 1);
            if (*id == 0)
                ret = 2;
            else if (StarRec_PAL_memcpy(*id, str, len) == 0)
                ret = 3;
            else if (dynstring_reset(conf->key) != 0)
                ret = 3;
            else if (dynstring_append(conf->key, s_0815af08) != 0)
                ret = 3;
            else if (dynstring_append(conf->key, s_0815af14, *id) != 0)
                ret = 3;
            else
                conf->devNo = no;
        }
    }
    if (ret != 1) {
        if (id != 0)
            internStarRec_PAL_free(id);
    }
    return ret;
}
