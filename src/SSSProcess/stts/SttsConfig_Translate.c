/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsConfig_Translate(struct SttsConfig *config, const char *key, char *out)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;
    int err;

    if (config == 0 || key == 0) {
        ret = 1;
    } else if (out == 0 || StarRec_PAL_memset(out, 0, 512) == 0) {
        ret = 1;
    } else if (key != 0 && *key != 0) {
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, key, &value, &size);
        if (err != 0) {
            if (err != 9)
                ret = 1;
            else if (StarRec_PAL_strcpy(out, key) == 0)
                ret = 1;
        } else if (size > 512) {
            ret = 1;
        } else if (StarRec_PAL_strncpy(out, value, size) == 0) {
            ret = 1;
        }
    }
    return ret;
}

