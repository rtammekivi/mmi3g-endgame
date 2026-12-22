/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

extern const unichar d_08179420[];

void GdmRes_OpJoin(struct GdmRes *res)
{
    struct GdmResValue *list;
    struct GdmResValue *sep;

    sep = GdmRes_PopRef(res);
    list = GdmRes_PopRef(res);
    GdmRes_PushRef(res, GdmRes_Join(res, list, GDMRES_EMPTY(sep) ? d_08179420 : sep->u.str));
    GdmRes_Release(res, &list);
    GdmRes_Release(res, &sep);
}
