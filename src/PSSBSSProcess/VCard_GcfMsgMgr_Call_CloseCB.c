/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardOpp {
    char pad00[0x1c];
    int busy;
    char address[0x34 - 0x20];
    unsigned int flags;
    char pad38[4];
    int handle;
};

struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
    char pad10[0xbc - 0x10];
    struct VCardOpp opp;
    char padfc[0x12c - 0xfc];
    int pending;
};

struct VCard_closeCtx {
    struct VCard *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_AbortAll(void *mgr) __asm__("FUN_08046b54");
int sVCard_OppObject_ClearAll(struct VCard *v) __asm__("FUN_0804d084");
int VCard_BssOppClientDisconnect_Call(struct VCard *p, const char *address, int handle) __asm__("FUN_0804fb0c");
int VCard_BssOppClose_Call(struct VCard *p, int handle) __asm__("FUN_0804ebdc");
int VCard_DAClose_Call(struct VCard *m) __asm__("FUN_0804ea28");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_0804fdb8");
int VCard_SendEvntRecvStatus(struct VCard *p, const char *name, int a, int b, int c) __asm__("FUN_0804ee9c");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_systemError[] __asm__("s_08242a2c");
extern const char msg_notOpened[] __asm__("s_08242f74");
extern const char empty_str[] __asm__("d_08242fa8");
extern const char msg_invalidState[] __asm__("s_08242fac");
extern const char msg_resultStringFailed[] __asm__("s_08242b5c");
extern const char id_result[] __asm__("s_08242bac");
extern const char msg_sysCallRespFailed[] __asm__("s_08242fcc");
extern const char str_aborted[] __asm__("s_08242c04");
extern const char msg_abortRespFailed[] __asm__("s_08243020");
extern const char msg_aborted[] __asm__("s_08243078");
extern const char msg_discarded[] __asm__("s_082430bc");

void VCard_GcfMsgMgr_Call_CloseCB(void *arg, int status) __asm__("FUN_0804d14c");

void VCard_GcfMsgMgr_Call_CloseCB(void *arg, int status)
{
    struct VCard_closeCtx *ctx = arg;
    const char *result = str_systemError;
    struct VCard *m;
    int ret;
    int state;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            m = ctx->m;
            ret = 1;
            state = 1;
            do {
                switch (state) {
                case 1:
                    if (m->opp.flags & 1)
                        state = 2;
                    else {
                        ret = 3;
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_notOpened);
                    }
                    break;
                case 2:
                    if (m->opp.busy == 0 && m->pending == 0)
                        VCard_SendEvntRecvStatus(m, empty_str, 0, 0, 0);
                    if (m->opp.flags & 16) {
                        VCard_BssOppClientDisconnect_Call(m, m->opp.address, m->opp.handle);
                        m->opp.flags &= ~16;
                        m->opp.handle = -1;
                    }
                    if (m->opp.flags & 2) {
                        VCard_BssOppClose_Call(m, m->opp.handle);
                        m->opp.flags &= ~2;
                        m->opp.handle = -1;
                    }
                    if (m->opp.flags & 4) {
                        VCard_DAClose_Call(m);
                        m->opp.flags &= ~4;
                    }
                    sVCard_OppObject_ClearAll(m);
                    GCFMsgMgr_AbortAll(m->gcfMsgMgr);
                    m->opp.flags &= ~1;
                    state = 0;
                    break;
                default:
                    CDispatcher_SendError2Router(m->owner, msg_invalidState);
                    state = 0;
                    break;
                }
            } while (state != 0);
            if (VcardResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
