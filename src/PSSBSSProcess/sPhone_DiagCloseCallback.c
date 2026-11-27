/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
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

struct DiagCloseCtx {
    struct sPhone *p;
    struct GcfResp *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GcfResp **resp) __asm__("FUN_080489a0");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
void sPhone_GcfMsgMgr_Call_DiagCloseCB(void) __asm__("FUN_08136084");
int sPhone_DiagCloseCallback(struct sPhone *p, struct GcfMsg *msg) __asm__("FUN_08134df8");

extern const char res_ok[] __asm__("s_08326018");
extern const char msg_dcInvalid[] __asm__("s_0832bbbc");
extern const char msg_dcType[] __asm__("s_0832bbec");
extern const char msg_dcRespHeader[] __asm__("s_0832bc20");
extern const char msg_dcMalloc[] __asm__("s_0832bc64");
extern const char msg_dcSendGcf[] __asm__("s_0832bca0");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dcResp[] __asm__("s_0832bcdc");

int sPhone_DiagCloseCallback(struct sPhone *p, struct GcfMsg *msg)
{
    int err = 0;
    struct GcfResp *resp = 0;
    const char *result = res_ok;
    struct DiagCloseCtx *ctx;

    if (p == 0)
        err = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(p->owner, msg_dcInvalid);
        err = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(p->owner, msg_dcType);
        err = 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        err = 1;
        CDispatcher_SendError2Router(p->owner, msg_dcRespHeader);
    } else {
        ctx = internStarRec_PAL_malloc(8);
        if (ctx == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dcMalloc);
            result = res_systemError;
            err = 1;
        } else {
            StarRec_PAL_memset(ctx, 0, 8);
            ctx->p = p;
            ctx->resp = resp;
            if (GCFMsgMgr_InsertSysCall(p->msgMgr, resp->id, ctx, sPhone_GcfMsgMgr_Call_DiagCloseCB) != 0) {
                internStarRec_PAL_free(ctx);
                CDispatcher_SendError2Router(p->owner, msg_dcSendGcf);
                result = res_systemError;
                err = 1;
            }
        }
        if (err == 1) {
            if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcResp);
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
