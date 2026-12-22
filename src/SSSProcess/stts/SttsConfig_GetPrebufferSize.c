/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165194[];

int SttsConfig_GetPrebufferSize(struct SttsConfig *config, int *value)
{
    int ret = 0;

    if (config == 0 || value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->voice->name, s_08165194, 0, 1024, 51200, 1024,
            value);
    return ret;
}

