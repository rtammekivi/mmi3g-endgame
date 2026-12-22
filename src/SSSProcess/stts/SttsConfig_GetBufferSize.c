/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081650d0[], s_081651c8[];

int SttsConfig_GetBufferSize(void *mgr, int *value)
{
    int ret = 0;

    if (mgr == 0 || value == 0)
        ret = 1;
    else
        ConfigMgr_GetValueIntegerElemDef(mgr, s_081650d0, s_081651c8, 0, 0, 0x200000, 0, value);
    return ret;
}

