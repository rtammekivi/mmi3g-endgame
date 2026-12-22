/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165134[];

int SttsConfig_GetStartupMode(struct SttsConfig *config, int *value, int *source)
{
    int ret = 0;

    if (config == 0 || value == 0)
        ret = 1;
    else {
        *source = 0;
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->stts->name, s_08165134, 0, 0, 4, 0,
            value);
    }
    return ret;
}

