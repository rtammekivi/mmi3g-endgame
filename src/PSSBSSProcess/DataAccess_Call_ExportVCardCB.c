/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_vcParser {
    char pad0[0x415c];
    int foldState;
    int request;
};

struct DA_oppObj {
    int open;
    char pad04[0xb4 - 0x04];
    struct DA_vcParser parser;
};

struct DA_Instance {
    void *owner;
    char pad004[0x98 - 0x04];
    void *sysCallHdr;
    char pad09c[0xbc - 0x9c];
    int svcOpen;
    char pad0c0[0xdc - 0xc0];
    int svcType;
    char pad0e0[0x12c - 0xe0];
    int sysCallId;
    const char *sysCall;
    char pad134[0x154 - 0x134];
    struct DA_oppObj *opp;
};

struct DA_vcItem {
    struct DA_Instance *inst;
    void *resp;
    unsigned int kind;
    int foldState;
    int pad10;
    void *names;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int SysCallMgr_CreateAbrtHeader(void *hdr, int id, int request, void **out) __asm__("FUN_08046f98");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DA_Instance *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");
int DA_vcExport_Type_VCARD(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                           int *pSendRequest) __asm__("FUN_080c0a58");
int DA_vcExport_Type_PROPERTY(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                              int *pSendRequest) __asm__("FUN_080c0290");
int DA_vcExport_Type_TERMINATE(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                               int *pSendRequest) __asm__("FUN_080bd8c8");
int DA_vcExport_CheckSendVCardBuf(struct DA_Instance *self, struct DA_oppObj *pOppObject,
                                  struct DA_vcParser *pParserObject, const char *pSysCallName, int mode,
                                  int *pResponse) __asm__("FUN_080c0690");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char s_TIMEOUT[] __asm__("s_082d7480");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_propertyFailed[] __asm__("s_082d73d0");
extern const char msg_terminateFailed[] __asm__("s_082d7428");
extern const char msg_abrtHeader[] __asm__("s_082d7494");
extern const char msg_sendAbort[] __asm__("s_082d74e8");
extern const char msg_discarded[] __asm__("s_082d7540");
extern const char msg_aborted[] __asm__("s_082d7594");
extern const char msg_respFailed[] __asm__("s_082d75e4");

void DataAccess_Call_ExportVCardCB(void *arg, int status) __asm__("FUN_080b8900");

void DataAccess_Call_ExportVCardCB(void *arg, int status)
{
    struct DA_vcItem *ctx = arg;
    const char *result = s_OK;
    int ret = 0;
    int send = 0;
    int response;
    void *abrt;
    struct DA_vcParser *parser;
    struct DA_oppObj *opp;

    if (ctx != 0 && ctx->inst != 0 && ctx->inst->owner != 0) {
        if (status == 1) {
            parser = &ctx->inst->opp->parser;
            opp = ctx->inst->opp;
            if (ctx->inst->svcOpen != 1 || ctx->inst->svcType != 3)
                result = s_NOT_ALLOWED;
            else {
                if (opp->open == 0)
                    opp->open = status;
                if (parser->foldState != ctx->foldState)
                    parser->foldState = 40;
                switch (ctx->kind) {
                case 0:
                    ret = DA_vcExport_Type_VCARD(ctx->inst, ctx, parser, &send);
                    if (ret == 0)
                        goto check;
                    CDispatcher_SendError2Router(ctx->inst->owner, msg_propertyFailed);
                    break;
                case 1:
                    ret = DA_vcExport_Type_PROPERTY(ctx->inst, ctx, parser, &send);
                    if (ret == 0)
                        goto check;
                    CDispatcher_SendError2Router(ctx->inst->owner, msg_propertyFailed);
                    break;
                case 2:
                    ret = DA_vcExport_Type_TERMINATE(ctx->inst, ctx, parser, &send);
                    if (ret == 0)
                        goto check;
                    CDispatcher_SendError2Router(ctx->inst->owner, msg_terminateFailed);
                    break;
                }
                if (ret == 0) {
check:
                    {
                        register int zero __asm__ ("r1") = 0;
                        int ko = 0x154;
                        int ks = 0x130;
                        struct DA_Instance *inst;
                        struct DA_oppObj *o;

                        response = zero;
                        result = s_OK;
                        inst = ctx->inst;
                        o = *(struct DA_oppObj **)((char *)inst + ko);
                        DA_vcExport_CheckSendVCardBuf(inst, o, &o->parser, *(const char **)((char *)inst + ks), send,
                                                      &response);
                    }
                    if (response == 0)
                        ;
                    else if (response == 1)
                        result = s_TIMEOUT;
                    else {
                        int ki = 0x12c;
                        abrt = 0;
                        result = s_SYSTEM_ERROR;
                        if (SysCallMgr_CreateAbrtHeader(ctx->inst->sysCallHdr, *(int *)((char *)ctx->inst + ki),
                                                        parser->request, &abrt) != 0)
                            CDispatcher_SendError2Router(ctx->inst->owner, msg_abrtHeader);
                        if (CDispatcher_SendGCFStruct2Router(ctx->inst->owner, abrt) != 0) {
                            GCFStruct_FreeGCFStruct(abrt);
                            CDispatcher_SendError2Router(ctx->inst->owner, msg_sendAbort);
                        }
                    }
                }
            }
            if (DataAccess_SendGCFResp(ctx->inst, ctx->resp, key_result, result) != 0)
                CDispatcher_SendError2Router(ctx->inst->owner, msg_respFailed);
            else
                ctx->resp = 0;
            opp = 0;
        } else if (status == 2) {
            CDispatcher_SendInfo2Router(ctx->inst->owner, msg_aborted);
            if (DataAccess_SendGCFResp(ctx->inst, ctx->resp, key_result, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->inst->owner, msg_respFailed);
            else
                ctx->resp = 0;
        } else
            CDispatcher_SendInfo2Router(ctx->inst->owner, msg_discarded);
    }
    if (ctx->names != 0)
        GCFStrArray_DeInit(&ctx->names);
    if (ctx->values != 0)
        GCFStrArray_DeInit(&ctx->values);
    if (ctx != 0)
        internStarRec_PAL_free(ctx);
}
