/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b30[];

int STTS_LoadConfig(void **mgr, const char *path)
{
    int ret = 0;

    if (mgr == 0)
        ret = 1;
    else if (path == 0 || *path == 0)
        ret = 7;
    if (ConfigMgr_Init(mgr) != 0)
        ret = 1;
    else if (ConfigMgr_LoadFile(*mgr, path, s_08164b30) != 0)
        ret = 7;
    return ret;
}

