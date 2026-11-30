/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_callCtx {
    struct SMS *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_PhoneSMS_GetMemState_Call(struct SMS *m, int *pMemState, int *pResult) __asm__("FUN_08097744");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int sSMS_MemStateFromPhone(unsigned int state) __asm__("FUN_08090f1c");
int SmsMemstate_toStr(int v, const char **out) __asm__("FUN_08097c08");
int SMS_Common_SysCallResp(struct SMS *m, void *req, const char *ident, const char *value) __asm__("FUN_08097df0");

extern const char str_memstateUndefined[] __asm__("s_082a99e0");
extern const char str_notAllowed[] __asm__("s_082a99f8");
extern const char msg_notOpen[] __asm__("s_082a9a10");
extern const char str_systemError[] __asm__("s_082a73f0");
extern const char msg_callFailed[] __asm__("s_082a9a4c");
extern const char msg_resultString[] __asm__("s_082a9aa8");
extern const char msg_memStateString[] __asm__("s_082a9af0");
extern const char id_result[] __asm__("s_082a7454");
extern const char msg_appendResult[] __asm__("s_082a9b38");
extern const char id_state[] __asm__("s_082a9b90");
extern const char msg_appendState[] __asm__("s_082a9b98");
extern const char msg_sendFailed[] __asm__("s_082a9bf0");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_abortRespFailed[] __asm__("s_082a9c48");
extern const char msg_aborted[] __asm__("s_082a9c9c");
extern const char msg_discarded[] __asm__("s_082a9ce8");

void SMS_GcfMsgMgr_Call_GetMemStateCB(void *arg, int status) __asm__("FUN_08094774");

void SMS_GcfMsgMgr_Call_GetMemStateCB(void *arg, int status)
{
    struct SMS_callCtx *ctx = arg;
    int memState;
    int result;
    const char *strResult;
    const char *strState;

    if (ctx != 0 && ctx->m != 0) {
        if (status == 1) {
            strState = str_memstateUndefined;
            strResult = 0;
            if (SMS_GetControlMode(ctx->m) != 2) {
                strResult = str_notAllowed;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if (SMS_PhoneSMS_GetMemState_Call(ctx->m, &memState, &result) != 0) {
                strResult = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_callFailed);
            } else if (SmsResult_toStr(SMS_FromPhoneResult(result), &strResult) != 0) {
                strResult = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            } else if (SmsMemstate_toStr(sSMS_MemStateFromPhone(memState), &strState) != 0) {
                strResult = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_memStateString);
            }
            if (GCFStruct_AppendIdentFV(ctx->req, id_result, strResult) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendResult);
            else if (GCFStruct_AppendIdentFV(ctx->req, id_state, strState) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendState);
            else if (CDispatcher_SendGCFStruct2Router(ctx->m->owner, ctx->req) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
