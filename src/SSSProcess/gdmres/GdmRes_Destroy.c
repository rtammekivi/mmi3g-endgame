/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmResBits_Destroy(struct GdmRes *res, struct GdmResBits **bits) __asm__("FUN_080fc114");
int GdmRes_Destroy(struct GdmRes *res) __asm__("FUN_080a8278");

int GdmRes_Destroy(struct GdmRes *res)
{
    struct GdmResHeap *heap;

    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    GdmRes_FreeCode(res, res->code);
    res->code = 0;
    if (res->stack != 0) {
        GdmRes_Unwind(res, 0);
        GdmResHeap_Free(res->heap, &res->stack);
    }
    if (res->empty != 0)
        GdmRes_Release(res, &res->empty);
    if (res->temp != 0)
        GdmRes_Release(res, &res->temp);
    if (res->args != 0)
        GdmRes_Release(res, &res->args);
    if (res->callPool != 0)
        GdmResPool_Destroy(res, &res->callPool);
    if (res->valuePool != 0)
        GdmResPool_Destroy(res, &res->valuePool);
    if (res->nodePool != 0)
        GdmResPool_Destroy(res, &res->nodePool);
    if (res->breakPool != 0)
        GdmResPool_Destroy(res, &res->breakPool);
    if (res->refs != 0)
        GdmResBits_Destroy(res, &res->refs);
    heap = res->heap;
    GdmResHeap_Free(heap, &res);
    if (heap != 0)
        GdmResHeap_Destroy(heap);
    return 0;
}
