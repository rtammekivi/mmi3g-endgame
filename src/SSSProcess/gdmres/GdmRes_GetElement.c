/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

struct GdmResValue *GdmRes_GetElement(struct GdmRes *res, struct GdmResValue *value, int n, const int *index, int type)
{
    int i;
    struct GdmResValue *ret;

    for (i = 0; i < n; i++) {
        if (!GDMRES_EMPTY(value)) {
            switch (value->type) {
            case 3:
            case 4: {
                int idx = index[i];
                if (idx < 0 || idx >= value->len) {
                    ret = type ? res->empty : 0;
                    goto done;
                }
                if (i == n - 1) {
                    if (type) {
                        ret = value->u.values[idx];
                        goto addref;
                    }
                    return value->u.values[idx];
                }
                value = value->u.values[idx];
                break;
            }
            case 2:
            case 5:
                ret = value;
                goto addref;
            default:
                break;
            }
        } else {
            ret = type ? res->empty : 0;
            goto done;
        }
    }
    ret = type ? 0 : res->empty;
    goto done;
addref:
    GdmRes_AddRef(ret);
    return ret;
done:
    return ret;
}
