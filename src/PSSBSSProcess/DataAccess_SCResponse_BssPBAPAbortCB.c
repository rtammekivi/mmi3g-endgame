/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_pbapData {
    char pad00[0x08];
    int busy;
};

struct DataAccess {
    void *owner;
    char pad04[0xb0 - 0x04];
    int state;
    void *resp;
    int count;
    char padbc[0x158 - 0xbc];
    struct DA_pbapData *pbap;
};

struct DA_abortCtx {
    struct DataAccess *m;
};

extern const char str_result[] __asm__("s_082d5fd4");
extern const char str_resultOk[] __asm__("s_082d5e94");
extern const char msg_sendFailed[] __asm__("s_082d8ae0");
extern const char msg_abort[] __asm__("s_082d8b38");
extern const char msg_discard[] __asm__("s_082d8b74");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DataAccess *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");

void DataAccess_SCResponse_BssPBAPAbortCB(void *arg, int status) __asm__("FUN_080b9ea4");

void DataAccess_SCResponse_BssPBAPAbortCB(void *arg, int status)
{
    struct DA_abortCtx *ctx = arg;
    void *resp = 0;
    int have = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (ctx->m->resp != 0) {
            resp = ctx->m->resp;
            have = 1;
        }
        if (status == 1) {
            ctx->m->pbap->busy = 0;
            if (have == 1 && resp != 0) {
                if (DataAccess_SendGCFResp(ctx->m, resp, str_result, str_resultOk) != 0) {
                    CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                }
                ctx->m->state = 0xff;
                ctx->m->resp = 0;
                ctx->m->count = 0;
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
