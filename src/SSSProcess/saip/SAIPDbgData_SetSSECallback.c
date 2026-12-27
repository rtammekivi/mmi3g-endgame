/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_SetSSECallback(struct SAIPDbgData *dbg, int id, int sseType, void *sse, int type, int remove)
{
    struct SaipSseCb *cb;
    int ret = 1;
    int found = 0;
    struct SaipSseCb *prev;

    if (dbg == 0) {
        ret = 5;
    } else {
        cb = dbg->callbacks;
        prev = 0;
        while (cb != 0 && !found) {
            if (cb->id == id) {
                found = 1;
                if (remove == 0) {
                    cb->type = type;
                } else if (sseDeRegisterCallback(sse, id) != 0) {
                    ret = 8;
                } else {
                    if (prev == 0)
                        dbg->callbacks = cb->next;
                    else
                        prev->next = cb->next;
                    internStarRec_PAL_free(cb);
                    cb = 0;
                }
            } else {
                if (cb != 0 || found) {
                    prev = cb;
                    cb = cb->next;
                } else {
                    prev = cb;
                    cb = cb->next;
                }
            }
        }
        if (!found) {
            if (remove == 0) {
                cb = internStarRec_PAL_calloc(1, sizeof(*cb));
                if (cb == 0) {
                    ret = 2;
                } else if (sseRegisterCallback(sse, id, sseType, SAIPDbgData_SSECallback, dbg) != 0) {
                    internStarRec_PAL_free(cb);
                    ret = 8;
                } else if (prev == 0) {
                    cb->id = id;
                    cb->type = type;
                    cb->next = 0;
                    dbg->callbacks = cb;
                } else {
                    cb->next = 0;
                    cb->id = id;
                    cb->type = type;
                    prev->next = cb;
                }
            } else {
                ret = 3;
            }
        }
    }
    return ret;
}
