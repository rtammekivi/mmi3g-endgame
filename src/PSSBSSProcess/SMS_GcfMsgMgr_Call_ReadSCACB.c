/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_readScaCtx {
    struct SMS *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_PhoneSMSReadSCA_Call(struct SMS *m, char *number, int size, int *type, long *result) __asm__("FUN_08096f1c");
int SMS_ReadSCA_SysCallResp(struct SMS *m, void *resp, int result, const char *number, int numberType) __asm__("FUN_0809944c");

extern const char msg_respFailed[] __asm__("s_082a6fe4");
extern const char msg_abortRespFailed[] __asm__("s_082a7028");
extern const char msg_aborted[] __asm__("s_082a7080");
extern const char msg_discarded[] __asm__("s_082a70c4");

void SMS_GcfMsgMgr_Call_ReadSCACB(void *arg, int status) __asm__("FUN_080917fc");

void SMS_GcfMsgMgr_Call_ReadSCACB(void *arg, int status)
{
    struct SMS_readScaCtx *ctx = arg;
    char number[64];
    long result = 5;
    int type = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            number[0] = 0;
            SMS_PhoneSMSReadSCA_Call(ctx->m, number, sizeof(number), &type, &result);
            if (SMS_ReadSCA_SysCallResp(ctx->m, ctx->req, result, number, type) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_ReadSCA_SysCallResp(ctx->m, ctx->req, 6, 0, 0) != 0)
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
