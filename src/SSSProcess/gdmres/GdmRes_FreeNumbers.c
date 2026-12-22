/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_FreeNumbers(struct GdmRes *res, struct GdmResNumber *numbers)
{
    if (numbers != 0)
        GdmResHeap_Free(res->heap, &numbers);
}
