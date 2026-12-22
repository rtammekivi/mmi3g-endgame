/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_Unwind(struct GdmRes *res, unsigned int sp)
{
    struct GdmResValue *value;

    while ((unsigned int)res->sp > sp) {
        if (GdmResBits_Get(res->refs, res->sp - 1) != 0) {
            value = GdmRes_PopRef(res);
            GdmRes_Release(res, &value);
        } else
            GdmRes_PopInt(res);
    }
}
