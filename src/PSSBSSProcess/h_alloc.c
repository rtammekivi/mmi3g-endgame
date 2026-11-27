/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");

struct bt_ioh *h_alloc(void)
{
    return internStarRec_PAL_malloc(sizeof(struct bt_ioh));
}
