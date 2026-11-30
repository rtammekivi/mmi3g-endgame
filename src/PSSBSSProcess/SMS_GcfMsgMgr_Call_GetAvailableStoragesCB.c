/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[336];
    void *mutex;
};

struct SMS_storageDevice {
    int storage;
    int deviceId;
};

struct SMS_callCtx {
    struct SMS *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *StarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id) __asm__("FUN_08091120");
int SMS_GetAvailableStorages_SysCallResp(struct SMS *m, void *req, struct SMS_storageDevice *list, unsigned int count,
                                         const int result) __asm__("FUN_08098868");

extern const char msg_notOpen[] __asm__("s_082a779c");
extern const char msg_mutexWait[] __asm__("s_082a77d0");
extern const char msg_callocFailed[] __asm__("s_082a781c");
extern const char msg_mutexSignal[] __asm__("s_082a7864");
extern const char msg_respFailed[] __asm__("s_082a78b4");
extern const char msg_abortRespFailed[] __asm__("s_082a7928");
extern const char msg_aborted[] __asm__("s_082a7994");
extern const char msg_discarded[] __asm__("s_082a79f4");

void SMS_GcfMsgMgr_Call_GetAvailableStoragesCB(void *arg, int status) __asm__("FUN_080920cc");

static int sSMS_GetAvailableStorages(struct SMS *m, struct SMS_storageDevice **list, unsigned int *count)
{
    int ret;
    unsigned int i;
    unsigned int n = 0;
    unsigned int k = 0;
    int found[4];

    if (SMS_GetControlMode(m) != 2) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_notOpen);
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_mutexWait);
    } else {
        StarRec_PAL_memset(found, 0, sizeof(found));
        *count = 0;
        for (i = 0; i < 4; i++) {
            ret = sSMS_GetDeviceID(m, i, 1, &found[i]);
            if (ret == 1)
                ;
            else if (ret == 2)
                ret = 1;
            else
                i = 4;
        }
        if (ret == 1) {
            for (i = 0; i < 4; i++)
                if (found[i] != 0)
                    n++;
            *list = StarRec_PAL_calloc(n, sizeof(**list));
            if (*list == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
            } else {
                StarRec_PAL_memset(*list, 0, n * sizeof(**list));
                for (i = 0; i < 4; i++) {
                    if (found[i] != 0) {
                        (*list)[k].deviceId = found[i];
                        (*list)[k].storage = i;
                        k++;
                    }
                }
                *count = k;
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
        }
    }
    return ret;
}

void SMS_GcfMsgMgr_Call_GetAvailableStoragesCB(void *arg, int status)
{
    struct SMS_callCtx *ctx = arg;
    struct SMS_storageDevice *list = 0;
    unsigned int count = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = sSMS_GetAvailableStorages(ctx->m, &list, &count);
            if (SMS_GetAvailableStorages_SysCallResp(ctx->m, ctx->req, list, count, ret) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_GetAvailableStorages_SysCallResp(ctx->m, ctx->req, 0, 0, 1) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (list != 0)
        StarRec_PAL_MemFree(list);
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
