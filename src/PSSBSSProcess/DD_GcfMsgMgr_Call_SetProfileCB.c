/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[0x648 - 4];
    char profile[16];
};

struct DD_profileCtx {
    struct DD *m;
    void *req;
    char profile[16];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DeviceData_Common_SysCallResp(struct DD *m, void *req, const char *ident, const char *value) __asm__("FUN_0808a3b8");

extern const char msg_noProfile[] __asm__("s_08288c84");
extern const char str_europe[] __asm__("s_08288cbc");
extern const char str_japan[] __asm__("s_08288cc4");
extern const char str_systemError[] __asm__("s_082887bc");
extern const char msg_resultStringFailed[] __asm__("s_08288ccc");
extern const char id_result[] __asm__("s_08288824");
extern const char msg_sysCallRespFailed[] __asm__("s_08288d20");
extern const char str_aborted[] __asm__("s_08288880");
extern const char msg_aborted[] __asm__("s_08288d78");
extern const char msg_discarded[] __asm__("s_08288dc8");

void DD_GcfMsgMgr_Call_SetProfileCB(void *arg, int status) __asm__("FUN_0807be6c");

static int sDeviceData_SetProfile(struct DD *m, const char *profile)
{
    int ret = 1;

    if (profile == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noProfile);
    } else if (StarRec_PAL_strcmp(profile, str_europe) == 0 || StarRec_PAL_strcmp(profile, str_japan) == 0)
        StarRec_PAL_strcpy(m->profile, profile);
    else
        ret = 4;
    return ret;
}

void DD_GcfMsgMgr_Call_SetProfileCB(void *arg, int status)
{
    struct DD_profileCtx *ctx = arg;
    const char *result = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = sDeviceData_SetProfile(ctx->m, ctx->profile);
            if (DdResult_toStr(ret, &result) == 1) {
                result = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            }
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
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
