/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void h_free(struct bt_ioh *h)
{
    internStarRec_PAL_free(h);
}
