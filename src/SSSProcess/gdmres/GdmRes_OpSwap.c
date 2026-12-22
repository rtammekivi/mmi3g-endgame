/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_OpSwap(struct GdmRes *res)
{
    int a = 0;
    int arefs;
    int b = 0;
    int brefs;
    struct GdmResValue *aref = 0;
    struct GdmResValue *bref = 0;

    arefs = GdmResBits_Get(res->refs, res->sp - 1);
    brefs = GdmResBits_Get(res->refs, res->sp - 2);
    if (arefs)
        aref = GdmRes_PopRef(res);
    else
        a = GdmRes_PopInt(res);
    if (brefs)
        bref = GdmRes_PopRef(res);
    else
        b = GdmRes_PopInt(res);
    if (arefs)
        GdmRes_PushRef(res, aref);
    else
        GdmRes_PushInt(res, a);
    if (brefs)
        GdmRes_PushRef(res, bref);
    else
        GdmRes_PushInt(res, b);
}
