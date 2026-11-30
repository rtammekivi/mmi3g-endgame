/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[36];
    void *oacore;
};

struct DD_switchCall {
    struct DD *m;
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
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_GetDeviceID(struct DD *m, unsigned int storage, int create, int *id) __asm__("FUN_0807c3dc");
int ObjectAccessCore_Begin(void *db, const char *name) __asm__("FUN_08079ec4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_Rollback(void *db, const char *name) __asm__("FUN_08079f9c");
int ObjectAccessCore_Device_Delete(void *db, int id) __asm__("FUN_08074b0c");
int ObjectAccessCore_DevProp_Set(void *db, int device, const char *name, const char *value) __asm__("FUN_08074df4");
int DeviceData_Switch_SysCallResp(struct DD *m, void *req, int result, int *ids, unsigned int count) __asm__("FUN_0808cf7c");
int DeviceData_Common_SysCallResp(struct DD *m, void *req, const char *ident, const char *value) __asm__("FUN_0808a3b8");

extern const char dd_bools[] __asm__("d_082893a2");
extern const char str_switched[] __asm__("s_082897f0");
extern const char trans_switch[] __asm__("s_08289a34");
extern const char msg_notOpen[] __asm__("s_08289a44");
extern const char msg_callocFailed[] __asm__("s_08289a84");
extern const char msg_deleteFailed[] __asm__("s_08289ad0");
extern const char msg_setFailed[] __asm__("s_08289b28");
extern const char msg_beginFailed[] __asm__("s_08289b80");
extern const char msg_commitFailed[] __asm__("s_08289bd8");
extern const char msg_rollbackFailed[] __asm__("s_08289c34");
extern const char msg_respFailed[] __asm__("s_08289c90");
extern const char id_result[] __asm__("s_08288824");
extern const char str_aborted[] __asm__("s_08288880");
extern const char msg_abortRespFailed[] __asm__("s_08289ce0");
extern const char msg_aborted[] __asm__("s_08289d34");
extern const char msg_discarded[] __asm__("s_08289d7c");

void DD_GcfMsgMgr_Call_SwitchCB(void *arg, int status) __asm__("FUN_0807c80c");

void DD_GcfMsgMgr_Call_SwitchCB(void *arg, int status)
{
    struct DD_switchCall *ctx = arg;
    int *ids = 0;
    unsigned int i = 0;
    int devOld = 0;
    int devNew = 0;
    int ret = 1;
    struct DD *m;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            m = ctx->m;
            if (DeviceData_GetControlMode(m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if ((ids = StarRec_PAL_calloc(ctx->count, sizeof(*ids))) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_callocFailed);
            } else {
                StarRec_PAL_memset(ids, 0, ctx->count * sizeof(*ids));
                for (; i < ctx->count; i++) {
                    devOld = 0;
                    devNew = 0;
                    if ((ret = sDeviceData_GetDeviceID(m, ctx->storages[i], 0, &devOld)) != 1)
                        continue;
                    if ((ret = sDeviceData_GetDeviceID(m, ctx->storages[i], 1, &devNew)) != 1)
                        continue;
                    if (devOld != 0 && devNew != 0) {
                        if (ObjectAccessCore_Begin(m->oacore, trans_switch) != 1) {
                            ret = 5;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_beginFailed);
                        } else {
                            if (ObjectAccessCore_Device_Delete(m->oacore, devNew) != 1) {
                                ret = 5;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_deleteFailed);
                            } else if (ObjectAccessCore_DevProp_Set(m->oacore, devOld, str_switched, dd_bools + 6) != 1) {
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
                            if (ObjectAccessCore_DevProp_Set(m->oacore, devOld, str_switched, dd_bools + 6) != 1) {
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
                    }
                }
            }
            if (DeviceData_Switch_SysCallResp(ctx->m, ctx->req, ret, ids, ctx->count) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
