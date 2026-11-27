/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void io_free(void *p) __asm__("FUN_081d81e4");

void io_free(void *p)
{
    internStarRec_PAL_free(p);
}
