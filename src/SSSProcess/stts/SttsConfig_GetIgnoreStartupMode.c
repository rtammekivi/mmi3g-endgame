/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816516c[];

int SttsConfig_GetIgnoreStartupMode(struct SttsConfig *config, int *value)
{
    int ret = 0;

    if (config == 0 || value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->voice->name, s_0816516c, 0, 0, 1, 0,
            value);
    return ret;
}

