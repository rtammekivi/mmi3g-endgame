/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

void OTD_FreeConceptNames(struct OtdText **list)
{
    struct OtdText *p;

    if (list != 0 && *list != 0) {
        for (p = *list; p->text != 0; p++) {
            internStarRec_PAL_free(p->text);
            p->text = 0;
            p->id = -1;
        }
        internStarRec_PAL_free(*list);
        *list = 0;
    }
}
