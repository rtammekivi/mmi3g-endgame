/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_freePtr(void **p) __asm__("FUN_082035c0");

int a2dp_freePtr(void **p)
{
    int ret = 0;

    if (p != 0) {
        internStarRec_PAL_free(*p);
        *p = 0;
        ret = 1;
    }
    return ret;
}
