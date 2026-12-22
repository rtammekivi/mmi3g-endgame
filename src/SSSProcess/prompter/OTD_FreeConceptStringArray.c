/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

void OTD_FreeConceptStringArray(unsigned short ***list)
{
    unsigned short **p;

    if (list != 0 && *list != 0) {
        for (p = *list; *p != 0; p++) {
            internStarRec_PAL_free(*p);
            *p = 0;
        }
        internStarRec_PAL_free(*list);
        *list = 0;
    }
}
