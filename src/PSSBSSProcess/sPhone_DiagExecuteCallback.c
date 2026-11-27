/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
    char pad04[0x18 - 0x04];
    void *fields;
};

struct GcfResp {
    char pad00[0x08];
    int id;
};

struct sPhone {
    void *owner;
    char pad04[0xef0 - 0x04];
    void *msgMgr;
};

struct DiagCtx {
    struct sPhone *p;
    struct GcfResp *resp;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GcfResp **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringList(void *a, void *list) __asm__("FUN_08048a80");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendDiagExecuteResp(struct sPhone *p, void *resp, int a, int b, const char *result) __asm__("FUN_08134f18");
void sPhone_DiagExecuteSysCallCB(void) __asm__("FUN_08135668");
int sPhone_DiagExecuteCallback(struct sPhone *p, struct GcfMsg *msg) __asm__("FUN_081350d4");

extern const char res_ok[] __asm__("s_08326018");
extern const char msg_deInvalid[] __asm__("s_0832bf40");
extern const char msg_deType[] __asm__("s_0832bf74");
extern const char msg_deRespHeader[] __asm__("s_0832bfa8");
extern const char id_paramList[] __asm__("s_0832ba7c");
extern const char msg_deParamList[] __asm__("s_0832bfec");
extern const char res_paramError[] __asm__("s_0832b9e8");
extern const char msg_deMalloc[] __asm__("s_0832bc64");
extern const char msg_deInit[] __asm__("s_0832c038");
extern const char msg_deAdd[] __asm__("s_0832c074");
extern const char msg_deSendGcf[] __asm__("s_0832bca0");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char msg_deResp[] __asm__("s_0832c0bc");

int sPhone_DiagExecuteCallback(struct sPhone *p, struct GcfMsg *msg)
{
    int err = 0;
    struct GcfResp *resp = 0;
    void *list = 0;
    const char *result = res_ok;
    struct DiagCtx *ctx;

    if (p == 0)
        err = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(p->owner, msg_deInvalid);
        err = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(p->owner, msg_deType);
        err = 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        err = 1;
        CDispatcher_SendError2Router(p->owner, msg_deRespHeader);
    } else {
        if (GCFStruct_GetNextFV4Name(msg->fields, id_paramList, &list) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_deParamList);
            result = res_paramError;
            err = 1;
        } else {
            ctx = internStarRec_PAL_malloc(12);
            if (ctx == 0) {
                CDispatcher_SendError2Router(p->owner, msg_deMalloc);
                result = res_systemError;
                err = 1;
            } else {
                StarRec_PAL_memset(ctx, 0, 12);
                ctx->p = p;
                ctx->resp = resp;
                if (GCFStrArray_Init(&ctx->list) != 0) {
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_deInit);
                    result = res_systemError;
                    err = 1;
                } else if (GCFStrArray_AddGcfFvStringList(ctx->list, list) != 0) {
                    GCFStrArray_DeInit(&ctx->list);
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_deAdd);
                    result = res_systemError;
                    err = 1;
                } else if (GCFMsgMgr_InsertSysCall(p->msgMgr, resp->id, ctx, sPhone_DiagExecuteSysCallCB) != 0) {
                    GCFStrArray_DeInit(&ctx->list);
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_deSendGcf);
                    result = res_systemError;
                    err = 1;
                }
            }
        }
        if (err == 1) {
            if (sPhone_SendDiagExecuteResp(p, resp, 0, 0, result) == 1) {
                CDispatcher_SendError2Router(p->owner, msg_deResp);
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
