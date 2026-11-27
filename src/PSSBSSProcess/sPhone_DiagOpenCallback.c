/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfAddr {
    const char *name;
};

struct GcfMsg {
    int type;
    char pad04[0x0c - 0x04];
    struct GcfAddr *src;
    char pad10[0x18 - 0x10];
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
    char padef4[0xf00 - 0xef4];
    char *diagAddr;
    char padf04[0xf90 - 0xf04];
    void *eventMgr;
};

struct DiagOpenCtx {
    struct sPhone *p;
    struct GcfResp *resp;
    int mode;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GcfResp **resp) __asm__("FUN_080489a0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringList(void *a, void *list) __asm__("FUN_08048a80");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendDiagOpenResp(struct sPhone *p, void *gcf, const char *result) __asm__("FUN_08134ae8");
void sPhone_DiagOpenSysCallCB(void) __asm__("FUN_08135400");
int sPhone_DiagOpenCallback(struct sPhone *p, struct GcfMsg *msg) __asm__("FUN_08134b3c");

extern const char res_systemError[] __asm__("s_0832b838");
extern const char msg_dgInvalid[] __asm__("s_0832b854");
extern const char msg_dgType[] __asm__("s_0832b884");
extern const char msg_dgRespHeader[] __asm__("s_0832b8b8");
extern const char msg_dgCalloc[] __asm__("s_0832b8f8");
extern const char msg_dgStrcpy[] __asm__("s_0832b930");
extern const char ev_diagClosed[] __asm__("s_08321a08");
extern const char msg_dgRegister[] __asm__("s_0832b968");
extern const char id_mode[] __asm__("s_0831c054");
extern const char msg_dgGetMode[] __asm__("s_0832b9a4");
extern const char res_paramError[] __asm__("s_0832b9e8");
extern const char mode_btConnector[] __asm__("s_0832ba04");
extern const char mode_compensator[] __asm__("s_0832ba28");
extern const char msg_dgBadMode[] __asm__("s_0832ba48");
extern const char id_paramList[] __asm__("s_0832ba7c");
extern const char msg_dgParamList[] __asm__("s_0832ba88");
extern const char msg_dgMalloc[] __asm__("s_0832bad0");
extern const char msg_dgInit[] __asm__("s_0832bb08");
extern const char msg_dgAdd[] __asm__("s_0832bb40");
extern const char msg_dgResp[] __asm__("s_0832bb84");

int sPhone_DiagOpenCallback(struct sPhone *p, struct GcfMsg *msg)
{
    int err = 0;
    struct GcfResp *resp = 0;
    const char *result = res_systemError;
    void *list = 0;
    const char *mode = 0;
    const char *addr;
    struct DiagOpenCtx *ctx;

    if (p == 0)
        err = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(p->owner, msg_dgInvalid);
        err = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(p->owner, msg_dgType);
        err = 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        err = 1;
        CDispatcher_SendError2Router(p->owner, msg_dgRespHeader);
    } else {
        addr = msg->src->name;
        if (p->diagAddr != 0) {
            internStarRec_PAL_free(p->diagAddr);
            p->diagAddr = 0;
        }
        p->diagAddr = internStarRec_PAL_calloc(StarRec_PAL_strlen(addr) + 1, 1);
        if (p->diagAddr == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgCalloc);
            err = 1;
        } else if (StarRec_PAL_strcpy(p->diagAddr, addr) == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgStrcpy);
            err = 1;
        } else if (EventMgr_RegisterEvent(p->eventMgr, ev_diagClosed, p->diagAddr) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgRegister);
            err = 1;
        } else if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgGetMode);
            result = res_paramError;
            err = 1;
        } else if (StarRec_PAL_strcmp(mode_btConnector, mode) != 0
                   && StarRec_PAL_strcmp(mode_compensator, mode) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgBadMode);
            result = res_paramError;
            err = 1;
        } else if (GCFStruct_GetNextFV4Name(msg->fields, id_paramList, &list) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_dgParamList);
            result = res_systemError;
            err = 1;
        } else {
            ctx = internStarRec_PAL_malloc(16);
            if (ctx == 0) {
                CDispatcher_SendError2Router(p->owner, msg_dgMalloc);
                result = res_systemError;
                err = 1;
            } else {
                StarRec_PAL_memset(ctx, 0, 16);
                ctx->p = p;
                ctx->resp = resp;
                if (StarRec_PAL_strcmp(mode_btConnector, mode) == 0)
                    ctx->mode = 1;
                else if (StarRec_PAL_strcmp(mode_compensator, mode) == 0)
                    ctx->mode = 2;
                if (GCFStrArray_Init(&ctx->list) != 0) {
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_dgInit);
                    result = res_systemError;
                    err = 1;
                } else if (GCFStrArray_AddGcfFvStringList(ctx->list, list) != 0) {
                    GCFStrArray_DeInit(&ctx->list);
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_dgAdd);
                    result = res_systemError;
                    err = 1;
                } else if (GCFMsgMgr_InsertSysCall(p->msgMgr, resp->id, ctx, sPhone_DiagOpenSysCallCB) != 0) {
                    GCFStrArray_DeInit(&ctx->list);
                    internStarRec_PAL_free(ctx);
                    CDispatcher_SendError2Router(p->owner, msg_dgResp);
                    result = res_systemError;
                    err = 1;
                }
            }
        }
        if (err == 1) {
            if (sPhone_SendDiagOpenResp(p, resp, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dgResp);
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
