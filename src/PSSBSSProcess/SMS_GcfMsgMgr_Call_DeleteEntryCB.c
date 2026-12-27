/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x68 - 0x04];
    char btaddr[0x16c - 0x68];
    void *oacore;
    char imei[0x20];
    char simid[0x20];
    char imsi[0x20];
};

struct SMS_deleteEntryCall {
    struct SMS *m;
    void *req;
    int objectId;
    unsigned int mode;
};

struct ObjectAccessObject {
    int id;
    int device;
    int type;
    int hashcode;
    char timestamp[20];
};

extern const char msg_notOpen[] __asm__("s_082a9d38");
extern const char msg_objectGet[] __asm__("s_082a9d68");
extern const char msg_objectType[] __asm__("s_082a9db4");
extern const char msg_storage[] __asm__("s_082a9dec");
extern const char id_switched[] __asm__("s_082a69d4");
extern const char str_true[] __asm__("s_082a6554");
extern const char msg_switched[] __asm__("s_082a9e24");
extern const char id_simid[] __asm__("s_082a66fc");
extern const char id_imsi[] __asm__("s_082a6790");
extern const char id_btaddr[] __asm__("s_082a6820");
extern const char id_imei[] __asm__("s_082a68b4");
extern const char msg_storageType[] __asm__("s_082a9e6c");
extern const char msg_notConnected[] __asm__("s_082a9e98");
extern const char msg_getEqual[] __asm__("s_082a9ee0");
extern const char msg_getIndex[] __asm__("s_082a9f30");
extern const char msg_noIndex[] __asm__("s_082a9f78");
extern const char msg_getIndex2[] __asm__("s_082a9fd8");
extern const char msg_deleteCall[] __asm__("s_082aa020");
extern const char msg_getId[] __asm__("s_082aa070");
extern const char msg_cmplxDelete[] __asm__("s_082aa0b8");
extern const char msg_objectDelete[] __asm__("s_082aa104");
extern const char str_systemError[] __asm__("s_082a73f0");
extern const char msg_resultString[] __asm__("s_082aa150");
extern const char id_result[] __asm__("s_082a7454");
extern const char msg_respFailed[] __asm__("s_082aa1a8");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_aborted[] __asm__("s_082aa1fc");
extern const char msg_discarded[] __asm__("s_082aa248");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int ObjectAccessCore_OICmplx_GetEqual(void *db, int objectId, int cmplxTypeId, void ***items, int *count)
    __asm__("FUN_08078884");
int ObjectAccessCore_OICmplx_Delete(void *db, int id, int type) __asm__("FUN_08078d20");
int ObjectAccessCore_Object_Delete(void *db, int id) __asm__("FUN_080760c4");
int ObjectAccessCore_Object_Get(void *core, struct ObjectAccessObject *o) __asm__("FUN_08075d94");
int sSMS_DevPropGetStorage(void *db, int id, unsigned int *storage) __asm__("FUN_080910ac");
int sSMS_DevPropCompare(void *db, int id, const char *name, const char *value) __asm__("FUN_08091058");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_PhoneSMS_Delete_Call(struct SMS *m, int index, int storage, int *pResult) __asm__("FUN_0809729c");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");

static __inline__ int sSMS_CheckObject(struct SMS *const m, int objectId, unsigned int *pStorage)
{
    int ret = 1;
    int match = 1;
    struct ObjectAccessObject obj;

    StarRec_PAL_memset(&obj, 0, sizeof(obj));
    obj.id = objectId;
    if (ObjectAccessCore_Object_Get(m->oacore, &obj) != 1) {
        ret = 4;
        CDispatcher_SendError2Router(m->owner, msg_objectGet);
    } else if (obj.type != 3) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_objectType);
    } else if (sSMS_DevPropGetStorage(m->oacore, obj.device, pStorage) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_storage);
    } else if (sSMS_DevPropCompare(m->oacore, obj.device, id_switched, str_true) != 1) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_switched);
    } else {
        if (*pStorage <= 3) {
            if (*pStorage != 1)
                if (sSMS_DevPropCompare(m->oacore, obj.device, id_simid, m->simid) == 1)
                    match = sSMS_DevPropCompare(m->oacore, obj.device, id_imsi, m->imsi) == 1;
                else
                    match = 0;
            if (*pStorage == 1 || *pStorage == 2) {
                if (sSMS_DevPropCompare(m->oacore, obj.device, id_btaddr, m->btaddr) != 1)
                    match = 0;
                else if (sSMS_DevPropCompare(m->oacore, obj.device, id_imei, m->imei) != 1)
                    match = 0;
            }
        } else {
            ret = 5;
            match = 0;
            CDispatcher_SendError2Router(m->owner, msg_storageType);
        }
        if (match == 0) {
            ret = 3;
            CDispatcher_SendError2Router(m->owner, msg_notConnected);
        }
    }
    return ret;
}

static __inline__ int sSMS_DeleteEntry(struct SMS *const m, int objectId, unsigned int mode)
{
    int ret;
    unsigned int storage;
    int count;
    void **items;
    int index;
    int result;
    int value;
    int phoneStorage;
    int i;

    items = 0;
    count = 0;
    i = 0;
    index = 0;
    if (SMS_GetControlMode(m) != 2) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_notOpen);
    } else {
        ret = sSMS_CheckObject(m, objectId, &storage);
        if (ret == 1 && (mode == 1 || mode == 2)) {
            if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 6, &items, &count) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getEqual);
            }
        }
        if (mode == 0) {
            if (ObjectAccessCore_Object_Delete(m->oacore, objectId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_objectDelete);
            }
        } else {
            switch (storage) {
            case 0:
            case 1:
            case 2:
                for (i = 0; (i < count) & (ret == 1); i++) {
                    if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 2, &index) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_getIndex);
                    } else if (index == 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_noIndex);
                    }
                }
                for (i = 0; (i < count) & (ret == 1); i++) {
                    value = 0;
                    if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 2, &index) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_getIndex2);
                    } else if ((phoneStorage = sSMS_StorageFromPhone(storage), SMS_PhoneSMS_Delete_Call(m, index, phoneStorage, &result)) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_deleteCall);
                    } else {
                        if ((ret = SMS_FromPhoneResult(result)) == 1 && mode == 1) {
                            if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 0, &value) != 0) {
                                ret = 5;
                                CDispatcher_SendError2Router(m->owner, msg_getId);
                            } else if (ObjectAccessCore_OICmplx_Delete(m->oacore, value, 6) != 1) {
                                ret = 5;
                                CDispatcher_SendError2Router(m->owner, msg_cmplxDelete);
                            }
                        }
                    }
                }
            case 3:
                if ((ret == 1) & (mode == 1)) {
                    if (ObjectAccessCore_Object_Delete(m->oacore, objectId) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_objectDelete);
                    }
                }
                break;
            }
        }
    }
    if (items != 0) {
        for (i = 0; i < count; i++)
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        StarRec_PAL_MemFree(items);
    }
    return ret;
}

void SMS_GcfMsgMgr_Call_DeleteEntryCB(void *arg, int status) __asm__("FUN_08094920");

void SMS_GcfMsgMgr_Call_DeleteEntryCB(void *arg, int status)
{
    struct SMS_deleteEntryCall *ctx = arg;
    const char *str = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (SmsResult_toStr(sSMS_DeleteEntry(ctx->m, ctx->objectId, ctx->mode), &str) == 1) {
                str = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            }
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str) != 0)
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
