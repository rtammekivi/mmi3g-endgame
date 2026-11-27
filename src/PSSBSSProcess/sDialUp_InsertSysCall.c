/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

struct DialUpCallCtx {
    struct DialUp *d;
    void *resp;
    void *args;
};

struct DialUpReq {
    int pad[2];
    int id;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sDialUp_InsertSysCall(struct DialUpCallCtx *ctx, struct DialUpReq *req, void (*cb)(void)) __asm__("FUN_08160d90");

int sDialUp_InsertSysCall(struct DialUpCallCtx *ctx, struct DialUpReq *req, void (*cb)(void))
{
    if (GCFStruct_CreateRespHeader(req, &ctx->resp) == 0) {
        if (GCFMsgMgr_InsertSysCall(ctx->d->msgMgr, req->id, ctx, cb) == 0)
            return 0;
        GCFStruct_FreeGCFStruct(ctx->resp);
    }
    internStarRec_PAL_free(ctx->args);
    internStarRec_PAL_free(ctx);
    return 1;
}
