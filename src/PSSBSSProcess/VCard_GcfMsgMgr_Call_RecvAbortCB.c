/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardOpp {
    char pad00[0x20];
    char address[0x34 - 0x20];
    unsigned int flags;
};

struct VCard {
    void *owner;
    char pad04[0xbc - 0x04];
    struct VCardOpp opp;
};

struct VCard_recvAbortCtx {
    struct VCard *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_0804fdb8");
int VCard_ServiceDisconnect_Event(struct VCard *vc, const char *address) __asm__("FUN_0804f0cc");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_systemError[] __asm__("s_08242a2c");
extern const char msg_notOpened[] __asm__("s_08242ca4");
extern const char msg_resultStringFailed[] __asm__("s_08242cec");
extern const char id_result[] __asm__("s_08242bac");
extern const char msg_sysCallRespFailed[] __asm__("s_08242d40");
extern const char str_aborted[] __asm__("s_08242c04");
extern const char msg_aborted[] __asm__("s_08242d98");
extern const char msg_discarded[] __asm__("s_08242de0");

void VCard_GcfMsgMgr_Call_RecvAbortCB(void *arg, int status) __asm__("FUN_0804cf68");

void VCard_GcfMsgMgr_Call_RecvAbortCB(void *arg, int status)
{
    struct VCard_recvAbortCtx *ctx = arg;
    const char *result = str_systemError;
    struct VCard *m;
    int ret = 1;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            m = ctx->m;
            if (!(m->opp.flags & 1)) {
                ret = 3;
                CDispatcher_SendError2Router(m->owner, msg_notOpened);
            } else if (VCard_ServiceDisconnect_Event(m, m->opp.address) == 1)
                ret = 5;
            if (VcardResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
