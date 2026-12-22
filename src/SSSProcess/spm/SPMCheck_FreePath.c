/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMCheck_FreePath(void *cdispatcher, char **path) __asm__("FUN_08078e28");

int SPMCheck_FreePath(void *cdispatcher, char **path)
{
    if (cdispatcher != 0) {
        if (path != 0) {
            if (*path != 0)
                internStarRec_PAL_free(*path);
        }
    }
}
