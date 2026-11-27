/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[264];
    int simReady;
};

struct SMS_callCtx {
    struct SMS *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_SetControlMode(struct SMS *m, int mode) __asm__("FUN_08091c18");
int SMS_Availability_Event(struct SMS *m, int value) __asm__("FUN_080960e4");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SMS_Common_SysCallResp(struct SMS *m, void *req, const char *ident, const char *value) __asm__("FUN_08097df0");

extern const char str_systemError[] __asm__("s_082a73f0");
extern const char msg_resultStringFailed[] __asm__("s_082a7408");
extern const char id_result[] __asm__("s_082a7454");
extern const char msg_sysCallRespFailed[] __asm__("s_082a745c");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_abortSysCallRespFailed[] __asm__("s_082a74c0");
extern const char msg_aborted[] __asm__("s_082a7510");
extern const char msg_discarded[] __asm__("s_082a7550");

void SMS_GcfMsgMgr_Call_CloseCB(void *arg, int status) __asm__("FUN_08091c64");

void SMS_GcfMsgMgr_Call_CloseCB(void *arg, int status)
{
    struct SMS_callCtx *ctx = arg;
    const char *result = str_systemError;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = SMS_SetControlMode(ctx->m, 0);
            ctx->m->simReady = 0;
            SMS_Availability_Event(ctx->m, 0);
            if (SmsResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortSysCallRespFailed);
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
