/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

void SSDsr_FreeList(void ***list)
{
    void **p;

    if (list != 0 && *list != 0) {
        for (p = *list; *p != 0; p++)
            *p = 0;
        internStarRec_PAL_free(*list);
        *list = 0;
    }
}

