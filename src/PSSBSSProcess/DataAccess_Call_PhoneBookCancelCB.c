/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-delete-null-pointer-checks */
typedef int __attribute__((__may_alias__)) mint;
struct DA_ev {
    int type;
    mint a;
    mint b;
};

struct DA_svc {
    int pad0;
    int pad4;
    int busy;
    int open;
};

struct DataAccess {
    void *owner;
    char pad04[0x08 - 0x04];
    void *protocol;
    char pad0c[0xb0 - 0x0c];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
    int opened;
    char padc0[0xc8 - 0xc0];
    int phase;
    char padcc[0xdc - 0xcc];
    int mode;
    char pade0[0xf8 - 0xe0];
    int (*fbusCb)(struct DA_ev *ev, void *ctx);
    void *fbusCtx;
    int (*l2cCb)(struct DA_ev *ev, void *ctx);
    void *l2cCtx;
    char pad108[0x110 - 0x108];
    const char *irmcAbort;
    char pad114[0x140 - 0x114];
    const char *pbapAbort;
    char pad144[0x148 - 0x144];
    struct DA_svc *irmc;
    struct DA_svc *fbus;
    struct DA_svc *l2c;
    char pad154[0x158 - 0x154];
    struct DA_svc *pbap;
};

struct DA_callCtx {
    struct DataAccess *m;
    void *req;
    int type;
};

struct ProtocolCmd {
    int cmd;
    int arg[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int Protocol_write(void *protocol, struct ProtocolCmd *cmd) __asm__("FUN_080ae710");
int DataAccess_BssIrmcAbort_SendCall(struct DataAccess *da, const char *pSysCallName) __asm__("FUN_080bb5bc");
int DataAccess_BssPBAPAbort_SendCall(struct DataAccess *da, const char *pSysCallName) __asm__("FUN_080bb6d4");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_NOT_SUPPORTED[] __asm__("s_082d6158");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_fbusCb[] __asm__("s_082d6ad4");
extern const char msg_l2cCb[] __asm__("s_082d6b14");
extern const char msg_writeFailed[] __asm__("s_082d6b50");
extern const char msg_irmcFailed[] __asm__("s_082d6bb4");
extern const char msg_pbapFailed[] __asm__("s_082d6c18");
extern const char msg_respFailed[] __asm__("s_082d6c7c");
extern const char msg_aborted[] __asm__("s_082d6cd0");
extern const char msg_discarded[] __asm__("s_082d6d28");

void DataAccess_Call_PhoneBookCancelCB(void *arg, int status) __asm__("FUN_080b8120");

void DataAccess_Call_PhoneBookCancelCB(void *arg, int status)
{
    int ret = 0;
    const char *str = s_OK;
    struct ProtocolCmd cmd;
    struct DA_ev ev;
    struct DA_ev ev2;
    struct DA_callCtx *ctx = arg;

    if (ctx != 0) {
        if (ctx->m != 0) {
            if (status == 1) {
                if (ctx->m->opened != 1)
                    str = s_NOT_ALLOWED;
                else {
                    ctx->m->pendingCmd = 9;
                    ctx->m->pendingReq = ctx->req;
                    ctx->m->pendingArg = 0;
                    if (ctx->m->mode == 1) {
                        if (ctx->m->fbusCb == 0) {
                            ret = 1;
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_fbusCb);
                        } else {
                            ev.a = 0;
                            ev.type = 2;
                            ev.b = 0;
                            ctx->m->fbusCb(&ev, ctx->m->fbusCtx);
                        }
                        cmd.cmd = 9;
                        if (Protocol_write(ctx->m->protocol, &cmd) != 0) {
                            ret = 1;
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_writeFailed);
                        } else
                            ctx->m->fbus->busy = 1;
                    } else if (ctx->m->mode == 2) {
                        if (ctx->m->l2cCb == 0) {
                            ret = 1;
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_l2cCb);
                        } else {
                            ev2.type = 2;
                            ev2.a = 0;
                            ev2.b = 0;
                            ctx->m->l2cCb(&ev2, ctx->m->l2cCtx);
                        }
                        cmd.cmd = 9;
                        if (Protocol_write(ctx->m->protocol, &cmd) != 0) {
                            ret = 1;
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_writeFailed);
                        } else
                            ctx->m->l2c->busy = 1;
                    } else if (ctx->m->mode == 0 || ctx->m->mode == 6) {
                        if (ctx->m->irmc->busy != 1) {
                            ret = 1;
                            str = s_NOT_ALLOWED;
                        } else {
                            ctx->m->irmc->open = 1;
                            if (DataAccess_BssIrmcAbort_SendCall(ctx->m, ctx->m->irmcAbort) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_irmcFailed);
                            ctx->m->irmc->busy = 0;
                            ctx->m->phase = 11;
                        }
                    } else if (ctx->type == 3) {
                        str = s_NOT_SUPPORTED;
                        ret = 1;
                    } else if (ctx->type == 4) {
                        if (ctx->m->pbap->open == 1) {
                            ctx->m->pbap->busy = 1;
                            if (DataAccess_BssPBAPAbort_SendCall(ctx->m, ctx->m->pbapAbort) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_pbapFailed);
                            ctx->m->phase = 11;
                            ctx->m->pbap->open = 0;
                        } else {
                            ret = 1;
                            str = s_NOT_ALLOWED;
                        }
                    } else {
                        str = s_NOT_SUPPORTED;
                        ret = 1;
                    }
                }
                if ((ctx->req != 0) & (ret == 1)) {
                    if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, str) != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
                    else
                        ctx->req = 0;
                    ctx->m->pendingCmd = 0xff;
                    ctx->m->pendingReq = 0;
                    ctx->m->pendingArg = 0;
                }
            } else if (status == 2) {
                CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
                if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, s_ABORTED) != 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
                else
                    ctx->req = 0;
            } else
                CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
        }
    }
    if (ctx != 0)
        StarRec_PAL_MemFree(ctx);
}
