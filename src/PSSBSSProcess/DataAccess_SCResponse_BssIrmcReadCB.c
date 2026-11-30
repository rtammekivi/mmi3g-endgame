/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_irmcObj {
    int open;
    int reading;
    int active;
    int aborted;
    int more;
};

struct DA_irmcSysCall {
    char pad00[0x08];
    int pending;
    int aborted;
};

struct DA_pdiParser {
    char pad00[0x0c];
    int status;
    char pad10[0x1c - 0x10];
    int (*parse)(void *obj, void *buf, int len);
    char pad20[0x38 - 0x20];
    void *obj;
};

struct DataAccess {
    void *owner;
    char pad04[0xa4 - 0x04];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
    char padb0[0xbc - 0xb0];
    int svcOpen;
    char padc0[0xc8 - 0xc0];
    int state;
    char padcc[0x10c - 0xcc];
    const char *readSysCall;
    const char *abortSysCall;
    char pad114[0x148 - 0x114];
    struct DA_irmcSysCall *irmcSysCall;
    char pad14c[0x17c - 0x14c];
    struct DA_pdiParser parser;
};

struct DA_irmcReadCtx {
    struct DataAccess *m;
    int codec;
    int error;
    int type;
    struct DA_irmcObj *irmc;
    void *parseBuf;
    int len;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int DataAccess_StrCodecString(int codec, const char **out) __asm__("FUN_08062670");
int DataAccess_SendGCFResp(struct DataAccess *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");
int DataAccess_BssIrmcAbort_SendCall(struct DataAccess *da, const char *pSysCallName) __asm__("FUN_080bb5bc");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char s_TIMEOUT[] __asm__("s_082d7480");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_badIrmc[] __asm__("s_082d7ac0");
extern const char msg_badParser[] __asm__("s_082d7b08");
extern const char msg_codecFailed[] __asm__("s_082d7b54");
extern const char msg_notOpen[] __asm__("s_082d7bb0");
extern const char msg_parseFailed[] __asm__("s_082d7bf0");
extern const char msg_readFailed[] __asm__("s_082d7c44");
extern const char msg_abortFailed[] __asm__("s_082d7ca8");
extern const char msg_respFailed[] __asm__("s_082d7d0c");
extern const char msg_abort[] __asm__("s_082d7d64");
extern const char msg_discard[] __asm__("s_082d7d9c");

void DataAccess_SCResponse_BssIrmcReadCB(void *arg, int status) __asm__("FUN_080b9000");

void DataAccess_SCResponse_BssIrmcReadCB(void *arg, int status)
{
    struct DA_irmcReadCtx *ctx = arg;
    const char *codec = 0;
    void *resp;
    const char *result;
    int have;
    int ok;
    int r;
    int err;

    if (ctx != 0 && ctx->m != 0) {
        if (ctx->irmc == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_badIrmc);
        else if ((void *)&ctx->m->parser.obj == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_badParser);
        else if (DataAccess_StrCodecString(ctx->codec, &codec) != 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_codecFailed);
        else if (ctx->m->svcOpen != 1 || (ctx->type != 0 && ctx->type != 6))
            CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
        else if (status == 1) {
            resp = 0;
            have = 0;
            result = s_OK;
            if (ctx->m->pendingReq != 0) {
                resp = ctx->m->pendingReq;
                have = 1;
            }
            if (ctx->irmc->open == 1 && ctx->irmc->reading == 1 && ctx->irmc->aborted == 0
                && ctx->irmc->active == 1) {
                err = ctx->error;
                ctx->irmc->reading = 0;
                if (err == 0) {
                    if (ctx->len != 0) {
                        ok = 0;
                        r = ctx->m->parser.parse(ctx->m->parser.obj, ctx->parseBuf, ctx->len);
                        switch (r) {
                        case 0:
                            ok = 1;
                            have = 0;
                            break;
                        case -1:
                            ctx->m->parser.status = status;
                            have = 0;
                            result = s_SYSTEM_ERROR;
                            break;
                        case -3:
                            have = 0;
                            result = s_ABORTED;
                            break;
                        default:
                            ok = 0;
                            have = 0;
                            result = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_parseFailed);
                            break;
                        }
                        if (ok == 1) {
                            if (ctx->irmc->more == 1 && ctx->irmc->reading == 0 && ctx->irmc->aborted == 0
                                && ctx->irmc->active == 1) {
                                if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->codec, ctx->m->readSysCall) != 0)
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_readFailed);
                                else
                                    ctx->irmc->reading = 1;
                            }
                        } else if (ctx->m->irmcSysCall->pending == 1) {
                            if (DataAccess_BssIrmcAbort_SendCall(ctx->m, ctx->m->abortSysCall) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_abortFailed);
                            else
                                ctx->m->irmcSysCall->aborted = 1;
                            ctx->m->irmcSysCall->pending = 0;
                            ctx->m->state = 11;
                        }
                    }
                } else if (err == 1) {
                    have = 0;
                    result = s_TIMEOUT;
                } else if (err == 2) {
                    have = 0;
                    result = s_SYSTEM_ERROR;
                } else if (err == 3) {
                    have = 0;
                    result = s_SYSTEM_ERROR;
                }
                if (have == 1 && resp != 0) {
                    if (DataAccess_SendGCFResp(ctx->m, resp, key_result, result) != 0) {
                        CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
                        GCFStruct_FreeGCFStruct(resp);
                    }
                    ctx->m->pendingCmd = 255;
                    ctx->m->pendingReq = 0;
                    ctx->m->pendingArg = 0;
                }
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    if (ctx->parseBuf != 0)
        internStarRec_PAL_free(ctx->parseBuf);
    if (ctx != 0)
        internStarRec_PAL_free(ctx);
}
