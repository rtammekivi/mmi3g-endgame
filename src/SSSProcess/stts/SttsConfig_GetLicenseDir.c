/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081650fc[];

int SttsConfig_GetLicenseDir(struct SttsConfig *config, struct DynString *dir)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;
    int err;

    if (config == 0 || dir == 0) {
        ret = 1;
    } else if (dynstring_reset(dir) != 0) {
        ret = 1;
    } else {
        err = ConfigMgr_GetValueString(config->mgr, config->stts->name, s_081650fc, &value, &size);
        if (err != 0 && err != 9) {
            ret = 1;
        } else if (err == 0) {
            if (dynstring_nappend(dir, value, size) != 0) {
                ret = 1;
                dynstring_reset(dir);
            } else {
                ret = STTS_AppendSlash(dir);
            }
        }
    }
    return ret;
}

