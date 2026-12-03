/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_svcRead {
    int pad0;
    int pending;
    int aborted;
    int flow;
};

struct DA_irmcObj {
    int open;
    int pending;
    int ready;
    int aborted;
    int flow;
};

struct DA_pbapObj {
    int open;
    int pending;
    int aborted;
    char pad0c[0xb0 - 0x0c];
    int flow;
};

struct DA_oppObj {
    int open;
    int pending;
    int aborted;
    int ready;
    char pad10[0x28 - 0x10];
    int flow;
};

struct DA_smlObj {
    char pad00[0x50];
    int flow;
    int pending;
};

struct DataAccess {
    void *owner;
    char pad04[0x4c - 0x04];
    int irmcCodec;
    int fbusCodec;
    int pbapCodec;
    int oppCodec;
    char pad5c[0xbc - 0x5c];
    int svcOpen;
    char padc0[0xc8 - 0xc0];
    int state;
    char padcc[0xdc - 0xcc];
    int mode;
    char pade0[0x10c - 0xe0];
    const char *irmcSysCall;
    char pad110[0x118 - 0x110];
    const char *fbusSysCall;
    char pad11c[0x124 - 0x11c];
    const char *fbl2cSysCall;
    const char *pbapSysCall;
    char pad12c[0x13c - 0x12c];
    const char *oppSysCall;
    char pad140[0x148 - 0x140];
    struct DA_irmcObj *irmc;
    struct DA_svcRead *fbus;
    struct DA_svcRead *fbl2c;
    struct DA_pbapObj *pbap;
    struct DA_oppObj *opp;
    struct DA_smlObj *sml;
};

struct DA_flowCtx {
    struct DataAccess *m;
    void *req;
    int flow;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DataAccess *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");
int smlc_SetCmdStatus(unsigned short status) __asm__("FUN_080c4bf0");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_respFailed[] __asm__("s_082d69d4");
extern const char msg_fbusFailed[] __asm__("s_082d7634");
extern const char msg_fbl2cFailed[] __asm__("s_082d7694");
extern const char msg_irmcFailed[] __asm__("s_082d7700");
extern const char msg_oppFailed[] __asm__("s_082d7760");
extern const char msg_smlFailed[] __asm__("s_082d77b8");
extern const char msg_discard[] __asm__("s_082d7800");
extern const char msg_abort[] __asm__("s_082d7854");
extern const char msg_abortRespFailed[] __asm__("s_082d78a4");

void DataAccess_Call_FlowControlCB(void *arg, int status) __asm__("FUN_080b8b30");

void DataAccess_Call_FlowControlCB(void *arg, int status)
{
    const char *str = s_OK;
    struct DA_flowCtx *ctx = arg;
    struct DataAccess *m;

    if (ctx == 0)
        return;
    if (ctx->m != 0 && ctx->m->owner != 0) {
        if (status == 1) {
            m = ctx->m;
            if (m->svcOpen != 1 || m->state != 12)
                str = s_NOT_ALLOWED;
            else if (ctx->flow == 1) {
                if (m->mode == 1) {
                    if (m->fbus->pending == 0 && m->fbus->aborted == 0) {
                        if (DataAccess_BssServiceRead_SendCall(m, m->fbusCodec, m->fbusSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_fbusFailed);
                        else
                            ctx->m->fbus->pending = 1;
                    }
                    ctx->m->fbus->flow = 1;
                } else if (m->mode == 2) {
                    if (m->fbl2c->pending == 0 && m->fbl2c->aborted == 0) {
                        if (DataAccess_BssServiceRead_SendCall(m, m->fbusCodec, m->fbl2cSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_fbl2cFailed);
                        else
                            ctx->m->fbl2c->pending = 1;
                    }
                    ctx->m->fbl2c->flow = 1;
                } else if (m->mode == 0 || m->mode == 6) {
                    if (m->irmc->pending == 0 && m->irmc->aborted == 0 && m->irmc->ready == 1) {
                        if (DataAccess_BssServiceRead_SendCall(m, m->irmcCodec, m->irmcSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_irmcFailed);
                        else
                            ctx->m->irmc->pending = 1;
                    }
                    ctx->m->irmc->flow = 1;
                } else if (m->mode == 4) {
                    if (m->opp->pending == 0 && m->opp->aborted == 0 && m->opp->ready == 1) {
                        if (DataAccess_BssServiceRead_SendCall(m, m->oppCodec, m->oppSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_oppFailed);
                        else
                            ctx->m->opp->pending = 1;
                    }
                    ctx->m->opp->flow = 1;
                } else if (m->mode == 3) {
                    if (m->pbap->aborted == 0 && m->pbap->pending == 0) {
                        if (DataAccess_BssServiceRead_SendCall(m, m->pbapCodec, m->pbapSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_oppFailed);
                        else
                            ctx->m->pbap->pending = 1;
                    }
                    ctx->m->pbap->flow = 1;
                } else if (ctx->m->mode == 5) {
                    ctx->m->sml->flow = 1;
                    if (ctx->m->sml->pending == 0) {
                        if (smlc_SetCmdStatus(200) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_smlFailed);
                        else
                            ctx->m->sml->pending = 1;
                    }
                }
            } else {
                if (m->mode == 1)
                    m->fbus->flow = 0;
                if (ctx->m->mode == 2)
                    ctx->m->fbl2c->flow = 0;
                if (ctx->m->mode == 0)
                    ctx->m->irmc->flow = 0;
                else if (ctx->m->mode == 4)
                    ctx->m->opp->flow = 0;
                if (ctx->m->mode == 3)
                    ctx->m->pbap->flow = 0;
                if (ctx->m->mode == 6)
                    ctx->m->irmc->flow = 0;
                if (ctx->m->mode == 5)
                    ctx->m->sml->flow = 0;
            }
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, str) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
