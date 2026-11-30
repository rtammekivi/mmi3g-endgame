/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_writeScaCtx {
    struct SMS *m;
    void *req;
    char number[0x48 - 0x08];
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_PhoneSMSWriteSCA_Call(struct SMS *m, const char *number, int type, int *result) __asm__("FUN_08096d04");
int SMS_WriteSCA_SysCallResp(struct SMS *m, void *resp, int result) __asm__("FUN_08099020");

extern const char msg_respFailed[] __asm__("s_082a6eb4");
extern const char msg_abortRespFailed[] __asm__("s_082a6ef8");
extern const char msg_aborted[] __asm__("s_082a6f54");
extern const char msg_discarded[] __asm__("s_082a6f9c");

void SMS_GcfMsgMgr_Call_WriteSCACB(void *arg, int status) __asm__("FUN_08091738");

void SMS_GcfMsgMgr_Call_WriteSCACB(void *arg, int status)
{
    struct SMS_writeScaCtx *ctx = arg;
    int result = 5;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            SMS_PhoneSMSWriteSCA_Call(ctx->m, ctx->number, ctx->type, &result);
            if (SMS_WriteSCA_SysCallResp(ctx->m, ctx->req, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_WriteSCA_SysCallResp(ctx->m, ctx->req, 6) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
