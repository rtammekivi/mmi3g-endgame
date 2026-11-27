/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[120];
    int simReady;
};

struct DD_callCtx {
    struct DD *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int DeviceData_SetControlMode(struct DD *m, int mode) __asm__("FUN_0807ba70");
int DD_Availability_EventV2(struct DD *m, int value) __asm__("FUN_08084b54");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DeviceData_Common_SysCallResp(struct DD *m, void *req, const char *ident, const char *value) __asm__("FUN_0808a3b8");

extern const char str_systemError[] __asm__("s_082887bc");
extern const char msg_resultStringFailed[] __asm__("s_082887d4");
extern const char id_result[] __asm__("s_08288824");
extern const char msg_sysCallRespFailed[] __asm__("s_0828882c");
extern const char str_aborted[] __asm__("s_08288880");
extern const char msg_abortSysCallRespFailed[] __asm__("s_08288894");
extern const char msg_aborted[] __asm__("s_082888e8");
extern const char msg_discarded[] __asm__("s_08288930");

void DD_GcfMsgMgr_Call_CloseCB(void *arg, int status) __asm__("FUN_0807babc");

void DD_GcfMsgMgr_Call_CloseCB(void *arg, int status)
{
    struct DD_callCtx *ctx = arg;
    const char *result = str_systemError;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = DeviceData_SetControlMode(ctx->m, 0);
            ctx->m->simReady = 0;
            DD_Availability_EventV2(ctx->m, 0);
            if (DdResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
