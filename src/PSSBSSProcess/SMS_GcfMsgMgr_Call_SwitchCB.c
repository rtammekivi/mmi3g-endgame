/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[336];
    void *mutex;
    char pad158[20];
    void *oacore;
};

struct SMS_switchCall {
    struct SMS *m;
    void *req;
    unsigned int *storages;
    unsigned int count;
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
int ObjectAccessCore_Begin(void *db, const char *name) __asm__("FUN_08079ec4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_Rollback(void *db, const char *name) __asm__("FUN_08079f9c");
int ObjectAccessCore_Device_Delete(void *db, int id) __asm__("FUN_08074b0c");
int ObjectAccessCore_DevProp_Set(void *db, int device, const char *name, const char *value) __asm__("FUN_08074df4");
int SMS_Switch_SysCallResp(struct SMS *m, void *req, int result, int *ids, unsigned int count) __asm__("FUN_0809a1c8");
int SMS_Common_SysCallResp(struct SMS *m, void *req, const char *ident, const char *value) __asm__("FUN_08097df0");

extern const char sms_str0[] __asm__("d_082a6550");
extern const char str_switched[] __asm__("s_082a69d4");
extern const char trans_switch[] __asm__("s_082a7a54");
extern const char msg_notOpen[] __asm__("s_082a7a64");
extern const char msg_mutexWait[] __asm__("s_082a7a9c");
extern const char msg_callocFailed[] __asm__("s_082a7aec");
extern const char msg_deleteFailed[] __asm__("s_082a7b38");
extern const char msg_setFailed[] __asm__("s_082a7b90");
extern const char msg_beginFailed[] __asm__("s_082a7be8");
extern const char msg_commitFailed[] __asm__("s_082a7c44");
extern const char msg_rollbackFailed[] __asm__("s_082a7ca0");
extern const char msg_mutexSignal[] __asm__("s_082a7cfc");
extern const char msg_respFailed[] __asm__("s_082a7d40");
extern const char id_result[] __asm__("s_082a7454");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_abortRespFailed[] __asm__("s_082a7d90");
extern const char msg_aborted[] __asm__("s_082a7de8");
extern const char msg_discarded[] __asm__("s_082a7e2c");

void SMS_GcfMsgMgr_Call_SwitchCB(void *arg, int status) __asm__("FUN_080922d4");

void SMS_GcfMsgMgr_Call_SwitchCB(void *arg, int status)
{
    struct SMS_switchCall *ctx = arg;
    int *ids = 0;
    unsigned int i = 0;
    int devOld = 0;
    int devNew = 0;
    int ret = 1;
    struct SMS *m;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            m = ctx->m;
            if (SMS_GetControlMode(m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if (StarRec_PAL_MutexWait(ctx->m->mutex) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_mutexWait);
            } else {
                if ((ids = StarRec_PAL_calloc(ctx->count, sizeof(*ids))) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_callocFailed);
                } else {
                    StarRec_PAL_memset(ids, 0, ctx->count * sizeof(*ids));
                    for (; i < ctx->count; i++) {
                        devOld = 0;
                        devNew = 0;
                        if ((ret = sSMS_GetDeviceID(m, ctx->storages[i], 0, &devOld)) != 1)
                            continue;
                        if ((ret = sSMS_GetDeviceID(m, ctx->storages[i], 1, &devNew)) != 1)
                            continue;
                        if (devOld != 0 && devNew != 0) {
                            if (ObjectAccessCore_Begin(m->oacore, trans_switch) != 1) {
                                ret = 5;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_beginFailed);
                            } else {
                                if (ObjectAccessCore_Device_Delete(m->oacore, devNew) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_deleteFailed);
                                } else if (ObjectAccessCore_DevProp_Set(m->oacore, devOld, str_switched, sms_str0 + 4) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_setFailed);
                                }
                                if (ret == 1) {
                                    if (ObjectAccessCore_Commit(m->oacore, trans_switch) != 1) {
                                        ret = 5;
                                        CDispatcher_SendError2Router(ctx->m->owner, msg_commitFailed);
                                    } else
                                        ids[i] = devOld;
                                } else if (ObjectAccessCore_Rollback(m->oacore, trans_switch) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_rollbackFailed);
                                }
                            }
                        } else if (devOld == 0 && devNew != 0)
                            ids[i] = devNew;
                        else if (devOld != 0 && devNew == 0) {
                            if (ObjectAccessCore_Begin(m->oacore, trans_switch) != 1) {
                                ret = 5;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_beginFailed);
                            } else {
                                if (ObjectAccessCore_DevProp_Set(m->oacore, devOld, str_switched, sms_str0 + 4) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_setFailed);
                                }
                                if (ret == 1) {
                                    if (ObjectAccessCore_Commit(m->oacore, trans_switch) != 1) {
                                        ret = 5;
                                        CDispatcher_SendError2Router(ctx->m->owner, msg_commitFailed);
                                    } else
                                        ids[i] = devOld;
                                } else if (ObjectAccessCore_Rollback(m->oacore, trans_switch) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_rollbackFailed);
                                }
                            }
                        } else if (ctx->count == 1)
                            ret = 3;
                    }
                }
                if (StarRec_PAL_MutexSignal(ctx->m->mutex) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_mutexSignal);
                }
            }
            if (SMS_Switch_SysCallResp(ctx->m, ctx->req, ret, ids, ctx->count) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    if (ids != 0)
        StarRec_PAL_MemFree(ids);
    if (ctx->storages != 0)
        StarRec_PAL_MemFree(ctx->storages);
    StarRec_PAL_MemFree(ctx);
}
