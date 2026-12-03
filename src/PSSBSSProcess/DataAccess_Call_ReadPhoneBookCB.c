/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PBAP_PullParam {
    int btHandle;
    const char *pObjectName;
    int maxCount;
    int vcOffset;
    const char *vcFilter;
    int vcFormat;
};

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

struct DA_oppObj {
    int open;
    int pending;
    int aborted;
    int ready;
    struct PBAP_PullParam pull;
    int flow;
};

struct DataAccess {
    void *owner;
    int pad04;
    void *protocol;
    char pad0c[0x4c - 0x0c];
    int irmcCodec;
    char pad50[0x58 - 0x50];
    int oppCodec;
    char pad5c[0x71 - 0x5c];
    unsigned char simBook;
    char pad72[0xa4 - 0x72];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
    char padb0[0xbc - 0xb0];
    int svcOpen;
    char padc0[0xc8 - 0xc0];
    int state;
    char padcc[0xd8 - 0xcc];
    int btHandle;
    int mode;
    int pade0;
    int entries;
    int entryCount;
    int entryPos;
    char padf0[0x10c - 0xf0];
    const char *irmcSysCall;
    char pad110[0x134 - 0x110];
    const char *pbapSysCall;
    char pad138[0x13c - 0x138];
    const char *oppSysCall;
    char pad140[0x148 - 0x140];
    struct DA_irmcObj *irmc;
    struct DA_svcRead *fbus;
    struct DA_svcRead *fbl2c;
    void *pbap;
    struct DA_oppObj *opp;
    char pad15c[0x184 - 0x15c];
    int vcardVersion;
};

enum DA_book { DA_BOOK_0, DA_BOOK_10 = 10 };

struct DA_readPbCtx {
    struct DataAccess *m;
    void *req;
    enum DA_book book;
};

struct ProtocolCmd {
    int cmd;
    int arg[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int DataAccess_SendGCFResp(struct DataAccess *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");
int Protocol_write(void *protocol, struct ProtocolCmd *cmd) __asm__("FUN_080ae710");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");
int DataAccess_BssIrmcPull_SendCall(struct DataAccess *da, const char *pObjectName) __asm__("FUN_080bb234");
int DataAccess_Bss_PullPhoneBook_SendCall(struct DataAccess *da, const char *sysCall, struct PBAP_PullParam *pCallParam) __asm__("FUN_080bb3c4");
int sDataAccess_CheckPhonebookType(struct DataAccess *m, unsigned int type) __asm__("FUN_080bd738");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char s_NOT_SUPPORTED[] __asm__("s_082d6158");
extern const char msg_noMem[] __asm__("s_082d674c");
extern const char msg_writeFailed[] __asm__("s_082d6794");
extern const char name_pb[] __asm__("s_082d67f4");
extern const char msg_irmcFailed[] __asm__("s_082d6804");
extern const char msg_irmcReadFailed[] __asm__("s_082d6858");
extern const char filter_sim[] __asm__("s_082d68b0");
extern const char filter_phone[] __asm__("s_082d68c4");
extern const char name_simPb[] __asm__("s_082d68d8");
extern const char name_och[] __asm__("s_082d68ec");
extern const char name_mch[] __asm__("s_082d68fc");
extern const char name_ich[] __asm__("s_082d690c");
extern const char msg_pullFailed[] __asm__("s_082d691c");
extern const char msg_oppReadFailed[] __asm__("s_082d697c");
extern const char msg_respFailed[] __asm__("s_082d69d4");
extern const char msg_aborted[] __asm__("s_082d6a28");
extern const char msg_discarded[] __asm__("s_082d6a7c");

void DataAccess_Call_ReadPhoneBookCB(void *arg, int status) __asm__("FUN_080b7d54");

void DataAccess_Call_ReadPhoneBookCB(void *arg, int status)
{
    int ret = 0;
    unsigned int flags = 0;
    const char *str = s_OK;
    struct DA_readPbCtx *ctx = arg;
    struct ProtocolCmd cmd;
    struct DataAccess *m;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (ctx->m->svcOpen != 1)
                str = s_NOT_ALLOWED;
            else {
                if (sDataAccess_CheckPhonebookType(ctx->m, ctx->book) != 0) {
                    ret = 1;
                    str = s_NOT_SUPPORTED;
                }
                m = ctx->m;
                if (m->mode == 1 || m->mode == 2) {
                    int ok = 1;
                    switch (ctx->book) {
                    case 0:
                        flags |= 1;
                        break;
                    case 1:
                        flags |= 2;
                        break;
                    case 2:
                        flags |= 4;
                        break;
                    case 4:
                        flags |= 16;
                        break;
                    case 5:
                        flags |= 8;
                        break;
                    default:
                        ok = 0;
                        break;
                    }
                    if (ctx->m->entries == 0) {
                        ret = 1;
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_noMem);
                    } else if (ok == 1) {
                        int r;

                        StarRec_PAL_memset((void *)ctx->m->entries, 0, 0x19a0);
                        ctx->m->entryCount = 0;
                        ctx->m->entryPos = 0;
                        cmd.arg[0] = flags;
                        cmd.arg[1] = ctx->m->entries;
                        cmd.cmd = 4;
                        cmd.arg[2] = 20;
                        ctx->m->pendingCmd = 4;
                        ctx->m->pendingReq = ctx->req;
                        ctx->m->pendingArg = 0;
                        if ((r = Protocol_write(ctx->m->protocol, &cmd)) != 0) {
                            ret = 1;
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_writeFailed);
                        } else {
                            if (ctx->m->mode == 1)
                                ctx->m->fbus->aborted = r;
                            if (ctx->m->mode == 2)
                                ctx->m->fbl2c->aborted = r;
                        }
                        ctx->m->state = 12;
                    }
                } else if (m->mode == 0 || m->mode == 6) {
                    struct DA_irmcObj *irmc = m->irmc;

                    m->pendingCmd = 4;
                    m->pendingReq = ctx->req;
                    m->pendingArg = 0;
                    m->entryCount = 0;
                    m->entryPos = 0;
                    if (DataAccess_BssIrmcPull_SendCall(m, name_pb) != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_irmcFailed);
                    if (irmc->flow == 1 && irmc->pending == 0) {
                        if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->m->irmcCodec, ctx->m->irmcSysCall) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_irmcReadFailed);
                        else
                            irmc->pending = 1;
                    }
                    ctx->m->state = 12;
                } else if (m->mode == 4) {
                    struct DA_oppObj *opp = m->opp;
                    struct PBAP_PullParam *p = &opp->pull;
                    int ok;

                    if (m->simBook == 1) {
                        p->btHandle = m->btHandle;
                        p->pObjectName = name_pb;
                        p->maxCount = 0xffff;
                        p->vcOffset = 0;
                        p->vcFilter = filter_sim;
                    } else {
                        p->btHandle = m->btHandle;
                        p->pObjectName = name_pb;
                        p->maxCount = 0xffff;
                        p->vcOffset = 0;
                        p->vcFilter = filter_phone;
                    }
                    p->vcFormat = m->vcardVersion != 1;
                    ok = 1;
                    switch (ctx->book) {
                    case 0:
                        p->pObjectName = name_simPb;
                        break;
                    case 1:
                        p->pObjectName = name_pb;
                        break;
                    case 3:
                        p->pObjectName = name_och;
                        break;
                    case 4:
                        p->pObjectName = name_mch;
                        break;
                    case 5:
                        p->pObjectName = name_ich;
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                        ok = 0;
                        break;
                    }
                    if (ok == 1) {
                        ctx->m->pendingCmd = 4;
                        ctx->m->pendingReq = ctx->req;
                        ctx->m->pendingArg = 0;
                        ctx->m->entryCount = 0;
                        ctx->m->entryPos = 0;
                        if (DataAccess_Bss_PullPhoneBook_SendCall(ctx->m, ctx->m->pbapSysCall, p) != 0)
                            CDispatcher_SendError2Router(ctx->m->owner, msg_pullFailed);
                        if (opp->flow == 1 && opp->pending == 0) {
                            if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->m->oppCodec, ctx->m->oppSysCall) != 0)
                                CDispatcher_SendError2Router(ctx->m->owner, msg_oppReadFailed);
                            else
                                opp->pending = 1;
                        }
                        ctx->m->state = 12;
                    }
                }
            }
            if (ret == 1) {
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
    internStarRec_PAL_free(ctx);
}
