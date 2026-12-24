/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

static inline unsigned int GdmRes_MaxCount(unsigned int size)
{
    return 0x7fffffff / size;
}

struct GdmResValue *GdmRes_NewList(struct GdmRes *res, unsigned int len, int refs)
{
    struct GdmResValue *value;
    int i;
    int size;

    if ((int)len <= 0)
        return res->empty;
    if (len > GdmRes_MaxCount(sizeof(int))) {
        res->error = 1;
        return 0;
    }
    value = GdmRes_NewValue(res);
    if (res->error != 0)
        return 0;
    value->len = len;
    value->type = refs ? 4 : 3;
    size = len * sizeof(int);
    if (refs) {
        value->u.values = GdmResHeap_Alloc(res->heap, size, value);
        if (value->u.values == 0) {
            res->error = 1;
            return 0;
        }
        for (i = 0; i < (int)len; i++)
            value->u.values[i] = res->empty;
    } else {
        value->u.ints = GdmResHeap_Alloc(res->heap, size, value);
        if (value->u.ints == 0) {
            res->error = 1;
            return 0;
        }
    }
    return value;
}
