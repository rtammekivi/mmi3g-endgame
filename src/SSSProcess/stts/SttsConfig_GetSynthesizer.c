/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081651b4[], s_081651b8[], s_081651c0[];

int SttsConfig_GetSynthesizer(struct SttsConfig *config, struct DynString *name, int *type)
{
    int ret = 0;
    const char *value = 0;
    unsigned int size = 0;
    int err;

    if (config == 0 || type == 0) {
        ret = 1;
    } else {
        *type = -1;
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651b4, &value, &size);
        if (err != 0) {
            if (err != 9)
                ret = 1;
        } else {
            if (StarRec_PAL_strncmp(value, s_081651b8, size) == 0) {
                if (StarRec_PAL_strlen(s_081651b8) == size)
                    *type = 1;
            } else if (StarRec_PAL_strncmp(value, s_081651c0, size) == 0 && StarRec_PAL_strlen(s_081651c0) == size)
                *type = 2;
            if (name != 0) {
                if (dynstring_reset(name) != 0)
                    ret = 1;
                else if (*type != -1 && dynstring_nappend(name, value, size) != 0)
                    ret = 1;
            }
        }
    }
    return ret;
}
