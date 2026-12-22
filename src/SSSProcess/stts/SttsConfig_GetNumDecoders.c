/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165200[];

int SttsConfig_GetNumDecoders(struct SttsConfig *config, int *count)
{
    int ret = 0;
    int err;

    if (config == 0 || count == 0) {
        ret = 1;
    } else {
        *count = 0;
        err = ConfigMgr_GetNumValueElems(config->mgr, config->voice->name, s_08165200, count);
        if (err != 0 && err != 9)
            ret = 1;
    }
    return ret;
}

