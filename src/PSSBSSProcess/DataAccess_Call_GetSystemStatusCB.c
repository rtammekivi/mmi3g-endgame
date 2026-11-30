/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DAState {
    int opened;
    int f04;
    int f08;
    int status;
};

struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    struct DAState state;
};

struct DA_callCtx {
    struct DataAccess *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char s_UNKNOWN[] __asm__("s_082d6ed8");
extern const char s_IDLE[] __asm__("s_082d6eec");
extern const char s_BUSY[] __asm__("s_082d6efc");
extern const char s_ERROR[] __asm__("s_082d6f0c");
extern const char key_status[] __asm__("s_082d6f1c");
extern const char msg_aborted[] __asm__("s_082d6f24");
extern const char key_call[] __asm__("s_082d6f7c");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char msg_respFailed[] __asm__("s_082d6f90");
extern const char msg_discarded[] __asm__("s_082d6fe4");

void DataAccess_Call_GetSystemStatusCB(void *arg, int status) __asm__("FUN_080b84cc");

void DataAccess_Call_GetSystemStatusCB(void *arg, int status)
{
    const char *str = s_UNKNOWN;
    struct DA_callCtx *ctx = arg;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (ctx->m->state.opened == 1) {
                if (ctx->m->state.status == 11)
                    str = s_IDLE;
                else if (ctx->m->state.status == 12)
                    str = s_BUSY;
                else
                    str = s_ERROR;
            }
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_status, str) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_call, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
