/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165144[];

int SttsConfig_GetSendInfoUsedAudioFiles(struct SttsConfig *config, int *value)
{
    int ret = 0;

    if (config == 0 || config->mgr == 0 || config->stts == 0)
        ret = 1;
    else if (value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(config->mgr, config->stts->name, s_08165144, 0, 0, 1, 0,
            value);
    return ret;
}

