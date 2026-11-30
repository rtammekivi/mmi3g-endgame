/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[0x278 - 0x04];
    char profile[1];
};

struct PB_setProfileCtx {
    struct PB *m;
    void *req;
    char profile[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int Phonebook_Common_SysCallResp(struct PB *m, void *req, const char *ident, const char *value) __asm__("FUN_0805cb18");

extern const char msg_noProfile[] __asm__("s_08251eb4");
extern const char str_europe[] __asm__("s_0824fb50");
extern const char str_japan[] __asm__("s_0824fb58");
extern const char str_china[] __asm__("s_0824fb60");
extern const char str_korea[] __asm__("s_0824fb68");
extern const char str_systemError[] __asm__("s_0824c978");
extern const char msg_resultStringFailed[] __asm__("s_08251eec");
extern const char id_result[] __asm__("s_0824cc10");
extern const char msg_sysCallRespFailed[] __asm__("s_08251f40");
extern const char str_aborted[] __asm__("s_0824cc70");
extern const char msg_aborted[] __asm__("s_08251f98");
extern const char msg_discarded[] __asm__("s_08251fe8");

void PB_GcfMsgMgr_Call_SetProfileCB(void *arg, int status) __asm__("FUN_08058664");

void PB_GcfMsgMgr_Call_SetProfileCB(void *arg, int status)
{
    struct PB_setProfileCtx *ctx = arg;
    const char *result = 0;
    struct PB *m;
    char *profile;
    int ret;

    if (ctx == 0)
        return;
    m = ctx->m;
    if (m != 0) {
        if (status == 1) {
            profile = ctx->profile;
            ret = 1;
            if (profile == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_noProfile);
            } else if (StarRec_PAL_strcmp(profile, str_europe) == 0 || StarRec_PAL_strcmp(profile, str_japan) == 0
                       || StarRec_PAL_strcmp(profile, str_china) == 0 || StarRec_PAL_strcmp(profile, str_korea) == 0)
                StarRec_PAL_strcpy(m->profile, profile);
            else
                ret = 4;
            __asm__ ("" : : "r" (m), "r" (profile));
            if (PbResult_toStr(ret, &result) == 1) {
                result = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            }
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
