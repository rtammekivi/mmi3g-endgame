/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbPhonebookData {
    int f[9];
};

struct PbStorageDataV2 {
    int f[2];
};

struct Phonebook {
    void *owner;
    char pad04[0xb8 - 0x04];
    char devId[0x38c - 0xb8];
    int dbHandle;
    char pad390[0x394 - 0x390];
    int mergeHandle;
    char pad398[0x3f4 - 0x398];
    struct PbPhonebookData phonebooks[13];
    struct PbPhonebookData phonebooks2[13];
    struct PbStorageDataV2 storages[7];
};

struct PB_deleteCtx {
    struct Phonebook *m;
    void *req;
    char devId[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results)
    __asm__("FUN_0805b2c4");
int sPhonebook_PhonebookDataReset(struct Phonebook *pb, struct PbPhonebookData *d) __asm__("FUN_0805350c");
int sPhonebook_StorageDataV2Reset(struct Phonebook *pb, struct PbStorageDataV2 *sd) __asm__("FUN_080530f0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int Phonebook_Common_SysCallResp(struct Phonebook *m, void *req, const char *ident, const char *value)
    __asm__("FUN_0805cb18");

extern const char str_systemError[] __asm__("s_0824c978");
extern const char msg_invalidDevId[] __asm__("s_0824ce10");
extern const char msg_notAllowed[] __asm__("s_0824ce48");
extern const char msg_paramInitFailed[] __asm__("s_0824ce90");
extern const char str_default[] __asm__("s_0824cee0");
extern const char msg_addFailed[] __asm__("s_0824cee8");
extern const char msg_mergeRemoveFailed[] __asm__("s_0824cf2c");
extern const char msg_resultInitFailed[] __asm__("s_0824cf98");
extern const char msg_baseRemoveFailed[] __asm__("s_0824cfe8");
extern const char msg_resultStringFailed[] __asm__("s_0824d050");
extern const char id_result[] __asm__("s_0824cc10");
extern const char msg_sysCallRespFailed[] __asm__("s_0824d0a0");
extern const char str_aborted[] __asm__("s_0824cc70");
extern const char msg_aborted[] __asm__("s_0824d0f4");
extern const char msg_discarded[] __asm__("s_0824d13c");

static int sPhonebook_DeletePhone(struct Phonebook *pb, const char *devId)
{
    int ret = 1;
    void *params = 0;
    void *results = 0;
    unsigned int i;

    if (devId == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_invalidDevId);
    } else if ((unsigned int)(Phonebook_GetControlMode(pb) - 3) <= 2)
        CDispatcher_SendInfo2Router(pb->owner, msg_notAllowed);
    else {
        if (GCFStrArray_Init(&params) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_paramInitFailed);
        } else if (GCFStrArray_Init(&results) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_resultInitFailed);
        } else if (GCFStrArray_Add(params, devId) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_addFailed);
        } else if (GCFStrArray_Add(params, str_default) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_addFailed);
        } else if (PB_DataBasePluginExec_Call(pb, pb->mergeHandle, -1, 12, params, results) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_mergeRemoveFailed);
        } else if (GCFStrArray_RemoveAll(results) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_resultInitFailed);
        } else if (PB_DataBasePluginExec_Call(pb, pb->dbHandle, -1, 14, params, results) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(pb->owner, msg_baseRemoveFailed);
        }
        if (params != 0)
            GCFStrArray_DeInit(&params);
        if (results != 0)
            GCFStrArray_DeInit(&results);
        if (StarRec_PAL_strcmp(devId, pb->devId) == 0) {
            for (i = 0; (i < 13) & (ret == 1); i++)
                ret = sPhonebook_PhonebookDataReset(pb, &pb->phonebooks[i]);
            for (i = 0; (i < 7) & (ret == 1); i++)
                ret = sPhonebook_StorageDataV2Reset(pb, &pb->storages[i]);
        }
    }
    return ret;
}

void PB_GcfMsgMgr_Call_DeleteCB(void *arg, int status) __asm__("FUN_08053898");

void PB_GcfMsgMgr_Call_DeleteCB(void *arg, int status)
{
    struct PB_deleteCtx *ctx = arg;
    const char *result = 0;
    struct Phonebook *m;

    if (ctx == 0)
        return;
    m = ctx->m;
    if (m != 0) {
        if (status == 1) {
            if (PbResult_toStr(sPhonebook_DeletePhone(m, ctx->devId), &result) == 1) {
                result = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            }
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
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
