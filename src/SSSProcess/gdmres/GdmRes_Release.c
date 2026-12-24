/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_Release(struct GdmRes *res, struct GdmResValue **value)
{
    int i;

    if (!GDMRES_EMPTY(*value) && --(*value)->refs == 0) {
        switch ((*value)->type) {
        case 4:
            for (i = 0; i < (*value)->len; i++)
                GdmRes_Release(res, &(*value)->u.values[i]);
            GdmResHeap_Free(res->heap, *value);
            break;
        case 5:
            for (i = 0; i < (*value)->len; i++)
                GdmRes_FreeNodes(res, (*value)->u.fields[i].tree);
            GdmResHeap_Free(res->heap, *value);
            break;
        case 2:
            GdmResHeap_Free(res->heap, *value);
            break;
        case 3:
            GdmResHeap_Free(res->heap, *value);
            break;
        }
        GdmResPool_Put(res->valuePool, value);
        *value = res->empty;
    }
}
