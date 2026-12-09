/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_svcObj {
    int open;
    int reading;
    int aborted;
    int active;
};

typedef int __attribute__((__may_alias__)) mint;
struct DA_writeEvt {
    int type;
    mint a;
    mint b;
};

struct DataAccess {
    void *owner;
    char pad04[0x50 - 0x04];
    int codec;
    char pad54[0xc8 - 0x54];
    int state;
    char padcc[0xf8 - 0xcc];
    int (*fbusCb)(struct DA_writeEvt *ev, void *userdata);
    void *fbusUserdata;
    int (*fbl2cCb)(struct DA_writeEvt *ev, void *userdata);
    void *fbl2cUserdata;
    char pad108[0x118 - 0x108];
    const char *fbusReadSysCall;
    char pad11c[0x124 - 0x11c];
    const char *fbl2cReadSysCall;
    char pad128[0x148 - 0x128];
    int fbusState;
    struct DA_svcObj *fbus;
    struct DA_svcObj *fbl2c;
};

struct DA_writeCtx {
    struct DataAccess *m;
    int pad04;
    int error;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");

extern const char msg_badExecType[] __asm__("s_082d8bb0");
extern const char msg_badFbusCb[] __asm__("s_082d8bf8");
extern const char msg_badFbusUserdata[] __asm__("s_082d8c40");
extern const char msg_fbusReadFailed[] __asm__("s_082d7634");
extern const char msg_badFbl2cCb[] __asm__("s_082d8c90");
extern const char msg_badFbl2cUserdata[] __asm__("s_082d8cd8");
extern const char msg_fbl2cReadFailed[] __asm__("s_082d7694");
extern const char fmt_unhandled[] __asm__("s_082d8d28");
extern const char msg_abort[] __asm__("s_082d8d88");
extern const char msg_discard[] __asm__("s_082d8dc4");

void DataAccess_SCResponse_BssServiceWriteCB(void *arg, int status) __asm__("FUN_080b9f7c");

void DataAccess_SCResponse_BssServiceWriteCB(void *arg, int status)
{
    struct DA_writeCtx *ctx = arg;
    struct DA_writeEvt fbusEv;
    struct DA_writeEvt fbl2cEv;
    char buf[100];
    struct DataAccess *m;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if ((unsigned int)status > 2)
            CDispatcher_SendError2Router(ctx->m->owner, msg_badExecType);
        else if (status == 1) {
            if (ctx->service == 1) {
                if (ctx->m->fbusCb == 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_badFbusCb);
                else if (ctx->m->fbusUserdata == 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_badFbusUserdata);
                else {
                    StarRec_PAL_memset(&fbusEv, 0, sizeof(fbusEv));
                    m = ctx->m;
                    if (ctx->error == 0) {
                        fbusEv.type = 3;
                        fbusEv.a = 0;
                        fbusEv.b = 0;
                        m->fbusCb(&fbusEv, m->fbusUserdata);
                        if (ctx->m->fbus->active == 1 && ctx->m->fbus->reading == 0 && ctx->m->fbus->aborted == 0) {
                            if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->m->codec, ctx->m->fbusReadSysCall) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_fbusReadFailed);
                            else
                                ctx->m->fbus->reading = status;
                        }
                    } else {
                        fbusEv.type = 4;
                        fbusEv.a = 0;
                        fbusEv.b = 0;
                        m->fbusCb(&fbusEv, m->fbusUserdata);
                        ctx->m->state = 13;
                    }
                }
            } else if (ctx->service == 2) {
                if (ctx->m->fbl2cCb == 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_badFbl2cCb);
                else if (ctx->m->fbl2cUserdata == 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_badFbl2cUserdata);
                else {
                    StarRec_PAL_memset(&fbl2cEv, 0, sizeof(fbl2cEv));
                    m = ctx->m;
                    if (ctx->error == 0) {
                        fbl2cEv.type = 3;
                        fbl2cEv.a = 0;
                        fbl2cEv.b = 0;
                        m->fbl2cCb(&fbl2cEv, m->fbl2cUserdata);
                        if (ctx->m->fbl2c->active == 1 && ctx->m->fbl2c->reading == 0
                            && ctx->m->fbl2c->aborted == 0) {
                            if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->m->codec, ctx->m->fbl2cReadSysCall) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_fbl2cReadFailed);
                            else
                                ctx->m->fbl2c->reading = status;
                        }
                    } else {
                        fbl2cEv.type = 4;
                        fbl2cEv.a = 0;
                        fbl2cEv.b = 0;
                        m->fbl2cCb(&fbl2cEv, m->fbl2cUserdata);
                        ctx->m->state = 13;
                    }
                }
            } else {
                StarRec_PAL_sprintf(buf, fmt_unhandled, ctx->service);
                CDispatcher_SendInfo2Router(ctx->m->owner, buf);
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
