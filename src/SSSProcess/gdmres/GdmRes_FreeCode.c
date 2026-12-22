/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline void GdmRes_FreeParams(struct GdmRes *res, struct GdmResParam *params, int count)
{
    int i;

    if (params != 0) {
        for (i = 0; i < count; i++)
            GdmRes_FreeNumbers(res, params[i].numbers);
        GdmResHeap_Free(res->heap, &params);
    }
}

void GdmRes_FreeCode(struct GdmRes *res, struct GdmResCode *code)
{
    int i;

    if (code == 0)
        return;
    if (code->externs != 0) {
        for (i = 0; i < code->nexterns; i++) {
            if (code->externs[i].values != 0)
                GdmResHeap_Free(res->heap, &code->externs[i].values);
            else
                GdmResHeap_Free(res->heap, &code->externs[i].types);
        }
        GdmResHeap_Free(res->heap, &code->externs);
    }
    if (code->texts != 0)
        GdmResHeap_Free(res->heap, &code->texts);
    if (code->funcs != 0) {
        for (i = 0; i < code->nfuncs; i++) {
            GdmRes_FreeNumbers(res, code->funcs[i].numbers);
            GdmRes_FreeParams(res, code->funcs[i].params, code->funcs[i].nparams);
        }
        GdmResHeap_Free(res->heap, &code->funcs);
    }
    if (code->events != 0)
        GdmResHeap_Free(res->heap, &code->events);
    GdmRes_FreeNumbers(res, code->constants);
    if (code->strings != 0)
        GdmResHeap_Free(res->heap, &code->strings);
    if (code->numbers != 0)
        GdmResHeap_Free(res->heap, &code->numbers);
    GdmResHeap_Free(res->heap, &code);
}
