/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081651a4[];

int SttsConfig_GetPhonemeMapFile(struct SttsConfig *config, struct DynString *name)
{
    int ret = 0;
    int err;
    const char *value = 0;
    unsigned int size = 0;

    if (config == 0 || name == 0) {
        ret = 1;
    } else if (dynstring_reset(name) != 0) {
        ret = 1;
    } else {
        err = ConfigMgr_GetValueString(config->mgr, config->voice->name, s_081651a4, &value, &size);
        if (err != 0) {
            if (err != 9)
                ret = 1;
        } else if (dynstring_nappend(name, value, size) != 0) {
            ret = 1;
        }
    }
    return ret;
}

