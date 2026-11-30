/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardOpp {
    char pad00[0x1c];
    int busy;
    char address[0x34 - 0x20];
    union {
        unsigned int flags;
    } u;
    char pad38[4];
    int handle;
};

struct VCardRecv {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    char pad14[0x24 - 0x14];
    int f24;
    int f28;
    int f2c;
    int pending;
};

struct VCard {
    void *owner;
    char pad04[0xbc - 0x04];
    struct VCardOpp opp;
    struct VCardRecv recv;
};

struct VCard_openCtx {
    struct VCard *m;
    void *req;
    char address[18];
    char service[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int VCard_BssOppOpen_Call(struct VCard *v, int *pSvcHandle) __asm__("FUN_0804e3ec");
int VCard_DASetEventDestination_Call(struct VCard *v) __asm__("FUN_0804e1c8");
int VCard_DASetParameter_Call(struct VCard *v, const char *pBdAddr) __asm__("FUN_0804f69c");
int VCard_DAOpen_Call(struct VCard *m, const char *pCommInstName, long handle, const char *pService)
    __asm__("FUN_0804e588");
int VCard_BssOppAccept_Call(struct VCard *p, int handle, const char *address) __asm__("FUN_0804e81c");
int VCard_BssOppClientConnect_Call(struct VCard *p, const char *address, int *handle) __asm__("FUN_0804f8e4");
int VCard_BssOppClose_Call(struct VCard *p, int handle) __asm__("FUN_0804ebdc");
int VCard_DAClose_Call(struct VCard *m) __asm__("FUN_0804ea28");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_0804fdb8");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_systemError[] __asm__("s_08242a2c");
extern const char msg_version[] __asm__("s_08242a48");
extern const char msg_badAddress[] __asm__("s_08242a94");
extern const char msg_badService[] __asm__("s_08242ac0");
extern const char str_OPP[] __asm__("s_08242af0");
extern const char str_OPPCLIENT[] __asm__("s_08242af4");
extern const char msg_invalidService[] __asm__("s_08242b00");
extern const char str_BSS_OPP[] __asm__("s_08242b20");
extern const char str_DA_BTSERVICE_OPP[] __asm__("s_08242b28");
extern const char msg_invalidState[] __asm__("s_08242b3c");
extern const char msg_resultStringFailed[] __asm__("s_08242b5c");
extern const char id_result[] __asm__("s_08242bac");
extern const char msg_sysCallRespFailed[] __asm__("s_08242bb4");
extern const char str_aborted[] __asm__("s_08242c04");
extern const char msg_aborted[] __asm__("s_08242c1c");
extern const char msg_discarded[] __asm__("s_08242c60");

void VCard_GcfMsgMgr_Call_OpenCB(void *arg, int status) __asm__("FUN_0804cc18");

static int sVCard_Open(struct VCard *m, const char *address, const char *pService)
{
    int ret = 5;
    int reopen = 0;
    int state = 1;

    if (m == 0)
        ;
    else if (address == 0)
        CDispatcher_SendError2Router(m->owner, msg_badAddress);
    else if (pService == 0)
        CDispatcher_SendError2Router(m->owner, msg_badService);
    else {
        do {
            switch (state) {
            case 1:
                if (m->opp.u.flags & 1) {
                    reopen = 1;
                    state = 8;
                } else {
                    StarRec_PAL_strcpy(m->opp.address, address);
                    if (StarRec_PAL_strcmp(str_OPP, pService) == 0) {
                        struct VCardRecv *r = &m->recv;
                        r->f04 = 0;
                        r->f0c = 1;
                        r->f10 = 0;
                        r->f08 = 0;
                        m->opp.u.flags &= ~8;
                        state = 2;
                        r->pending = 0;
                    } else if (StarRec_PAL_strcmp(str_OPPCLIENT, pService) == 0) {
                        m->opp.handle = -1;
                        state = 3;
                        m->recv.f24 = 0;
                        m->recv.f28 = 0;
                        m->recv.f2c = 0;
                        m->recv.pending = 1;
                    } else {
                        state = 0;
                        CDispatcher_SendError2Router(m->owner, msg_invalidService);
                    }
                }
                break;
            case 2:
                state = 0;
                if (VCard_BssOppOpen_Call(m, &m->opp.handle) == 0) {
                    m->opp.u.flags |= 2;
                    state = 4;
                    if (m->opp.busy == 0)
                        state = 7;
                }
                break;
            case 4:
                state = 8;
                if (VCard_DASetEventDestination_Call(m) == 0)
                    state = 5;
                break;
            case 5:
                state = 8;
                if (VCard_DASetParameter_Call(m, m->opp.address) == 0)
                    state = 6;
                break;
            case 6:
                state = 8;
                if (VCard_DAOpen_Call(m, str_BSS_OPP, m->opp.handle, str_DA_BTSERVICE_OPP) == 0) {
                    m->opp.u.flags |= 4;
                    state = 7;
                }
                break;
            case 7:
                state = 8;
                if (VCard_BssOppAccept_Call(m, m->opp.handle, m->opp.address) == 0) {
                    m->opp.u.flags |= 1;
                    ret = 1;
                    state = 0;
                }
                break;
            case 3:
                if (VCard_BssOppClientConnect_Call(m, m->opp.address, &m->opp.handle) == 0) {
                    m->opp.u.flags |= 0x11;
                    ret = 1;
                }
                state = 0;
                break;
            case 8:
                if (m->opp.u.flags & 2) {
                    VCard_BssOppClose_Call(m, m->opp.handle);
                    m->opp.u.flags &= ~2;
                    m->opp.handle = -1;
                }
                if (m->opp.u.flags & 4) {
                    VCard_DAClose_Call(m);
                    m->opp.u.flags &= ~4;
                }
                m->opp.u.flags &= ~1;
                state = 0;
                if (reopen == 1) {
                    reopen = 0;
                    state = 1;
                }
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_invalidState);
                state = 0;
                break;
            }
        } while (state != 0);
    }
    return ret;
}

void VCard_GcfMsgMgr_Call_OpenCB(void *arg, int status)
{
    struct VCard_openCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_version);
            if (VcardResult_toStr(sVCard_Open(ctx->m, ctx->address, ctx->service), &result) == 1)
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
