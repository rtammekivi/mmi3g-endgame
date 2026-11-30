/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_pbapData {
    char pad00[0x0c];
    int busy;
};

struct DataAccess {
    void *owner;
    char pad04[0x60 - 0x04];
    int target;
    char pad64[0xa4 - 0x64];
    int pendingCmd;
    void *pendingReq;
    int pendingArg;
    char padb0[0x158 - 0xb0];
    struct DA_pbapData *pbap;
    char pad15c[0x188 - 0x15c];
    int invalidData;
    char pad18c[0x19c - 0x18c];
    void (*notify)(void *, void *);
    char pad1a0[0x1b4 - 0x1a0];
    void *notifyArg;
    char pad1b8[0x280 - 0x1b8];
    char devData[0x29c - 0x280];
    char notifyData[0x2b4 - 0x29c];
    int *pbEntry;
};

struct DA_respCtx {
    struct DataAccess *m;
    unsigned int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int DataAccess_DeviceData_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc214");
int DataAccess_Phonebook_PDIPropertyEvent(struct DataAccess *m, void *data, int a, int b) __asm__("FUN_080bc34c");
int DataAccess_SendGCFResp(struct DataAccess *m, void *resp, const char *name, const char *value) __asm__("FUN_08065c18");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char s_NOT_SUPPORTED[] __asm__("s_082d6158");
extern const char s_INVALID_DATA[] __asm__("s_082d5fa8");
extern const char s_TIMEOUT[] __asm__("s_082d7480");
extern const char msg_devDataFailed[] __asm__("s_082d87e0");
extern const char msg_pbFailed[] __asm__("s_082d884c");
extern const char msg_sendFailed[] __asm__("s_082d856c");
extern const char msg_abort[] __asm__("s_082d88bc");
extern const char msg_discard[] __asm__("s_082d88fc");

void DataAccess_SCResponse_PBAP_PullPhoneBookCB(void *arg, int status) __asm__("FUN_080b9b08");

void DataAccess_SCResponse_PBAP_PullPhoneBookCB(void *arg, int status)
{
    struct DA_respCtx *ctx = arg;
    const char *str = s_SYSTEM_ERROR;
    void *resp = 0;
    int have = 1;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (ctx->m->pendingReq != 0)
            resp = ctx->m->pendingReq;
        if (status == 1) {
            switch (ctx->result) {
            case 0:
                str = s_OK;
                break;
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                str = s_NOT_SUPPORTED;
                break;
            case 4:
            case 10:
                str = s_SYSTEM_ERROR;
                break;
            case 11:
                if (ctx->m->invalidData != 0)
                    str = s_INVALID_DATA;
                else
                    str = s_ABORTED;
                break;
            case 12:
                str = s_TIMEOUT;
                break;
            }
            ctx->m->pbap->busy = 0;
            if (ctx->result == 0) {
                if (ctx->m->target == 1) {
                    if (DataAccess_DeviceData_PDIPropertyEvent(ctx->m, ctx->m->devData, 2, 38) != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_devDataFailed);
                } else if (ctx->m->pbEntry != 0) {
                    *ctx->m->pbEntry = 2;
                    if (DataAccess_Phonebook_PDIPropertyEvent(ctx->m, ctx->m->pbEntry, 2, 38) != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_pbFailed);
                    StarRec_PAL_memset(ctx->m->pbEntry, 0, 0x794);
                }
                if (ctx->m->notify != 0)
                    ctx->m->notify(ctx->m->notifyArg, ctx->m->notifyData);
            }
            if (have == 1 && resp != 0) {
                if (DataAccess_SendGCFResp(ctx->m, resp, key_result, str) != 0) {
                    CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                }
                ctx->m->pendingCmd = 0xff;
                ctx->m->pendingReq = 0;
                ctx->m->pendingArg = 0;
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
