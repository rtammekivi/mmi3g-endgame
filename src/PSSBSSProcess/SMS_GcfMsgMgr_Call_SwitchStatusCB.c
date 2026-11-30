/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[336];
    void *mutex;
    char pad158[8];
    int smsFormat;
};

struct SMS_switchStatusCall {
    struct SMS *m;
    void *req;
    int storage;
    int index;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int sSMS_SwitchTEStatus(struct SMS *m, int index, int *status) __asm__("FUN_08093e7c");
int sSMS_PhoneSMSReadDetail(struct SMS *m, int storage, int index, char *buf, int format, int mark, int *status)
    __asm__("FUN_08091d68");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SMS_Common_SysCallResp(struct SMS *m, void *req, const char *ident, const char *value) __asm__("FUN_08097df0");

extern const char msg_notOpen[] __asm__("s_082a97c8");
extern const char msg_mutexWait[] __asm__("s_082a9804");
extern const char msg_mutexSignal[] __asm__("s_082a9858");
extern const char msg_resultString[] __asm__("s_082a98a0");
extern const char id_result[] __asm__("s_082a7454");
extern const char msg_respFailed[] __asm__("s_082a98f4");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_aborted[] __asm__("s_082a9948");
extern const char msg_discarded[] __asm__("s_082a9998");

void SMS_GcfMsgMgr_Call_SwitchStatusCB(void *arg, int status) __asm__("FUN_080945ac");

static int sSMS_SwitchStatus(struct SMS *m, int index, int storage)
{
    int ret;
    char buf[468];
    int st;
    int s;

    st = 0;
    if (m == 0)
        ret = 5;
    else if (storage == 3)
        ret = sSMS_SwitchTEStatus(m, index, &st);
    else {
        s = sSMS_StorageFromPhone(storage);
        if (s == 6)
            ret = 4;
        else
            ret = sSMS_PhoneSMSReadDetail(m, s, index, buf, m->smsFormat, 1, &st);
    }
    return ret;
}

void SMS_GcfMsgMgr_Call_SwitchStatusCB(void *arg, int status)
{
    struct SMS_switchStatusCall *ctx = arg;
    const char *result = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (SMS_GetControlMode(ctx->m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if (StarRec_PAL_MutexWait(ctx->m->mutex) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_mutexWait);
            } else {
                ret = sSMS_SwitchStatus(ctx->m, ctx->index, ctx->storage);
                if (StarRec_PAL_MutexSignal(ctx->m->mutex) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_mutexSignal);
                }
            }
            if (SmsResult_toStr(ret, &result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            else if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
