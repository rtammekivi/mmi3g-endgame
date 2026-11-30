/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
};

struct DmlMgr_removeCtx {
    struct DmlMgr *m;
    void *req;
    char addr[18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");

extern const char dml_ok[] __asm__("s_0823f644");
extern const char dml_error[] __asm__("s_0823f650");
extern const char id_result[] __asm__("s_0823f660");
extern const char dml_nullAddr[] __asm__("s_0823f84c");
extern const char msg_appendFailed[] __asm__("s_0823f860");
extern const char msg_sendFailed[] __asm__("s_0823f8bc");
extern const char msg_respFailed[] __asm__("s_0823f920");
extern const char msg_aborted[] __asm__("s_0823f97c");
extern const char msg_discarded[] __asm__("s_0823f9d0");

void DmlMgr_GcfMsgMgr_SysCallRemoveDeviceCB(void *arg, int status) __asm__("FUN_08049d9c");

void DmlMgr_GcfMsgMgr_SysCallRemoveDeviceCB(void *arg, int status)
{
    struct DmlMgr_removeCtx *ctx = arg;
    const char *result = dml_ok;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (StarRec_PAL_strcmp(ctx->addr, dml_nullAddr) == 0) {
                if (DmlMgrDeviceList_Clear(ctx->m->devList) != 0)
                    result = dml_error;
            } else if (DmlMgrDeviceList_Remove(ctx->m->devList, ctx->addr) != 0)
                result = dml_error;
            if (GCFStruct_AppendIdentFV(ctx->req, id_result, result) != 0) {
                GCFStruct_FreeGCFStruct(ctx->req);
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
            } else if (CDispatcher_SendGCFStruct2Router(ctx->m->owner, ctx->req) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DmlMgr_Common_SysCallResp(ctx->m, ctx->req, id_result, dml_error) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
