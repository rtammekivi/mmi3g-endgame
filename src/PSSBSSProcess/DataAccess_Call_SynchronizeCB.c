/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DAState {
    int opened;
    int protocol;
    int service;
    int phase;
    char pad10[0x20 - 0x10];
    int mode;
};

struct DASync {
    int pad0;
    char addr[48];
    void *ds;
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
};

struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    struct DAState state;
    char pade0[0x15c - 0xe0];
    struct DASync *sync;
};

struct DA_syncCall {
    struct DataAccess *m;
    void *req;
    int pad8;
    char addr[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int DataSync_synchronize(void *ds, const char *addr, void *cfg) __asm__("FUN_080905f0");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_noSyncObject[] __asm__("s_082d71e4");
extern const char s_PARAMETER_ERROR[] __asm__("s_082d7228");
extern const char msg_strncpyFailed[] __asm__("s_082d7244");
extern const char msg_syncFailed[] __asm__("s_082d7290");
extern const char msg_respFailed[] __asm__("s_082d72dc");
extern const char msg_discarded[] __asm__("s_082d732c");
extern const char msg_aborted[] __asm__("s_082d7380");

void DataAccess_Call_SynchronizeCB(void *arg, int status) __asm__("FUN_080b874c");

void DataAccess_Call_SynchronizeCB(void *arg, int status)
{
    int ret = 0;
    const char *str = s_OK;
    struct DA_syncCall *ctx = arg;
    struct DASync *sync;

    if (ctx == 0)
        return;
    if (ctx->m != 0 && ctx->m->owner != 0) {
        sync = ctx->m->sync;
        if (sync == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_noSyncObject);
        else if (status == 1) {
            if (ctx->m->state.opened != 1 || ctx->m->state.service != 8 || ctx->m->state.mode != 5) {
                str = s_NOT_ALLOWED;
                ret = 1;
            } else {
                if (StarRec_PAL_strncpy(sync->addr, ctx->addr, StarRec_PAL_strlen(ctx->addr)) == 0) {
                    ret = 1;
                    str = s_PARAMETER_ERROR;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_strncpyFailed);
                }
                sync->pendingCmd = 4;
                sync->pendingReq = ctx->req;
                sync->pendingArg = 0;
                if (DataSync_synchronize(sync->ds, ctx->addr, (char *)ctx->m + 0xcc) != 1) {
                    ret = 1;
                    str = s_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_syncFailed);
                }
                ctx->m->state.phase = 12;
            }
            if (ret == 1) {
                if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, str) != 0)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
                else
                    ctx->req = 0;
                ctx->m->sync->pendingCmd = 0xff;
                ctx->m->sync->pendingReq = 0;
                ctx->m->sync->pendingArg = 0;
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
    StarRec_PAL_MemFree(ctx);
}
