/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[172];
    int storageDeleted;
    int simReady;
    char pad184[708];
    int simState;
};

struct PB_callCtx {
    struct PB *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int sPhonebook_DeleteStorageAndPhonebooks(struct PB *m, void *storage, void *phonebooks) __asm__("FUN_0805326c");
int Phonebook_SetControlMode(struct PB *m, int mode) __asm__("FUN_080540fc");
int PB_Availability_EventV2(struct PB *m, int value) __asm__("FUN_080595a4");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int Phonebook_Common_SysCallResp(struct PB *m, void *req, const char *ident, const char *value) __asm__("FUN_0805cb18");

extern const char str_systemError[] __asm__("s_0824c978");
extern const char id_result[] __asm__("s_0824cc10");
extern const char str_aborted[] __asm__("s_0824cc70");
extern const char msg_resultStringFailed[] __asm__("s_0824dcb0");
extern const char msg_sysCallRespFailed[] __asm__("s_0824dd00");
extern const char msg_abortSysCallRespFailed[] __asm__("s_0824dd54");
extern const char msg_aborted[] __asm__("s_0824dda8");
extern const char msg_discarded[] __asm__("s_0824ddec");

void PB_GcfMsgMgr_Call_CloseCB(void *arg, int status) __asm__("FUN_08054148");

void PB_GcfMsgMgr_Call_CloseCB(void *arg, int status)
{
    struct PB_callCtx *ctx = arg;
    const char *result = str_systemError;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (ctx->m->storageDeleted == 0)
                sPhonebook_DeleteStorageAndPhonebooks(ctx->m, (char *)ctx->m + 0xb8, (char *)ctx->m + 0x33c);
            ret = Phonebook_SetControlMode(ctx->m, 0);
            ctx->m->simState = 0;
            ctx->m->simReady = 0;
            PB_Availability_EventV2(ctx->m, 0);
            if (PbResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
