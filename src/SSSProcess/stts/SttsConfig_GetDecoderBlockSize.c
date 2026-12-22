/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165180[];

int SttsConfig_GetDecoderBlockSize(struct SttsConfig *config, int *value)
{
    int ret = 0;

    if (config == 0 || value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->voice->name, s_08165180, 0, 512, 51200, 4096,
            value);
    return ret;
}

