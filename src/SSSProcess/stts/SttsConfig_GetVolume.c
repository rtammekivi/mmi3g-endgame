/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_0816515c[];

int SttsConfig_GetVolume(struct SttsConfig *config, int *value, int min, int max, int def)
{
    int ret = 0;

    if (config == 0 || value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->voice->name, s_0816515c, 0, min, max, def, value);
    return ret;
}

