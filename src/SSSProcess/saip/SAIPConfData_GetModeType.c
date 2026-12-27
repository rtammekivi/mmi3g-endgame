/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer  */
#include "saipmodule.h"

extern char s_0815aea8[], s_0815aeb4[], s_0815aec0[], s_0815af48[];

static inline int SAIPConfData_ReadModeType(struct SAIPConfData *conf, unsigned int *type)
{
    dynstring_t *section;
    int ret = 1;
    int err;
    const char *key;
    int len;
    int found;
    int inputs;
    int references;
    int recordings;

    if (conf == 0 || type == 0)
        ret = 5;
    if (ret == 1) {
        *type = 3;
        err = 0;
        key = 0;
        len = 0;
        found = 0;
        inputs = 0;
        references = 0;
        recordings = 0;
        section = conf->section;
        err = ConfigMgr_GetKeyElem(conf->configMgr, section->str, 0, &key, &len);
        if (err != 0) {
            if (err == 9)
                *type = 0;
            else
                ret = 6;
        } else {
            err = ConfigMgr_GetValueIntegerElem(conf->configMgr, section->str, s_0815aea8, 0, &inputs);
            if (err != 0 && err != 9)
                ret = 6;
            else {
                if (err == 0)
                    found = 1;
                err = ConfigMgr_GetValueIntegerElem(conf->configMgr, section->str, s_0815aeb4, 0, &references);
                if (err != 0 && err != 9)
                    ret = 6;
                else {
                    if (err == 0)
                        found = 1;
                    err = ConfigMgr_GetValueIntegerElem(conf->configMgr, section->str, s_0815aec0, 0, &recordings);
                    if (err != 0) {
                        if (err != 9)
                            ret = 6;
                    } else
                        found = 1;
                }
                if (ret == 1) {
                    if (found == 1) {
                        if (inputs + references + recordings == 0)
                            *type = 1;
                        else
                            *type = 3;
                    } else
                        ret = 6;
                }
            }
        }
    }
    return ret;
}

int SAIPConfData_GetModeType(struct SAIPConfData *conf, const char *mode, unsigned int *type)
{
    int ret = 1;

    if (conf == 0)
        return 4;
    if (type == 0)
        return 4;
    if (SAIPConfData_Reset(conf) != 1)
        return 3;
    if (dynstring_append(conf->section, s_0815af48, conf->instName, mode) != 0)
        return 3;
    ret = SAIPConfData_ReadModeType(conf, type);
    if (ret == 1 && *type > 3)
        ret = 3;
    return ret;
}
