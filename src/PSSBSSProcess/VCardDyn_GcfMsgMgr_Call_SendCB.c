/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
};

struct VCardDyn_sendCtx {
    struct VCardDyn *m;
    void *req;
    void *objectIds;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int sVCardDyn_Send(struct VCardDyn *m, void *objectIds) __asm__("FUN_0809c2c4");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_080a0784");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");

extern const char s_SYSTEM_ERROR[] __asm__("s_082b468c");
extern const char s_ABORTED[] __asm__("s_082b4954");
extern const char key_result[] __asm__("s_082b48f4");
extern const char msg_resultStr[] __asm__("s_082b66cc");
extern const char msg_respFailed[] __asm__("s_082b6720");
extern const char msg_aborted[] __asm__("s_082b6778");
extern const char msg_discarded[] __asm__("s_082b67c0");

void VCardDyn_GcfMsgMgr_Call_SendCB(void *arg, int status) __asm__("FUN_0809d1e4");

void VCardDyn_GcfMsgMgr_Call_SendCB(void *arg, int status)
{
    struct VCardDyn_sendCtx *ctx = arg;
    const char *result = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (VcardResult_toStr(sVCardDyn_Send(ctx->m, ctx->objectIds), &result) == 1) {
                result = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStr);
            }
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, key_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, key_result, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    if (ctx->objectIds != 0)
        GCFStrArray_DeInit(&ctx->objectIds);
    StarRec_PAL_MemFree(ctx);
}
