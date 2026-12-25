/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

static inline int SAIPDbgData_FreeRequest(struct SAIPDbgData *res, int handle)
{
    int ret = 1;
    struct SaipDbgRequest *event;

    if (res == 0)
        ret = 5;
    else if (handle != 0) {
        event = (struct SaipDbgRequest *)handle;
        if (event->gcf != 0) {
            if (GCFParse_FreeGCFStruct(res->parser, event->gcf) != 0)
                ret = 3;
            event->gcf = 0;
            internStarRec_PAL_free(event);
        }
    }
    return ret;
}

int SAIPDbgData_FreeRequests(struct SAIPDbgData *res)
{
    int ret = 1;
    int event;
    struct SaipDbgRequest *next;

    if (res == 0)
        ret = 5;
    else {
        next = res->requests;
        while (next != 0) {
            event = (int)next;
            next = next->next;
            if (SAIPDbgData_FreeRequest(res, event) != 1)
                ret = 3;
        }
        res->requests = 0;
        res->lastRequest = 0;
    }
    return ret;
}
