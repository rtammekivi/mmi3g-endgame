/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b058[];

static inline int SAIPDbgData_AppendRequest(struct SAIPDbgData *dbg, struct GCFStruct *gcf)
{
    int ret = 1;
    struct SaipDbgRequest *last = 0;
    struct SaipDbgRequest *req;
    char *msg = 0;
    struct GCFStruct *copy = 0;

    if (GCFCreator_Create(gcf, &msg) != 0 || GCFParse_Parse(dbg->parser, msg,
                                                            &copy) != 0 || GCFCreator_FreeGCFMsg(msg) != 0)
        ret = 3;
    else {
        last = dbg->requests;
        while (last != 0 && last->next != 0)
            last = last->next;
        req = internStarRec_PAL_calloc(1, sizeof(*req));
        if (req == 0)
            ret = 2;
        else if (last == 0) {
            req->gcf = copy;
            req->next = 0;
            dbg->requests = req;
            dbg->lastRequest = req;
        } else {
            req->gcf = copy;
            req->next = 0;
            last->next = req;
        }
    }
    return ret;
}

int SAIPDbgData_AddRequest(struct SAIPDbgData *dbg, struct GCFStruct *gcf)
{
    const char *str = 0;
    int mode = 8;

    if (dbg == 0)
        return 5;
    if (gcf == 0)
        return 4;
    if (GCFStruct_GetIdentifier(gcf, s_0815b058, &str) != 0)
        return 3;
    if (str == 0)
        return 3;
    if (SAIPDbgData_ParseMode(str, &mode) != 1)
        return 3;
    if (mode == 8)
        return SAIPDbgData_FreeRequests(dbg);
    return SAIPDbgData_AppendRequest(dbg, gcf);
}
