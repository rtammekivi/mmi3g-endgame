/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_storageDevice {
    int storage;
    int deviceId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_badCall[] __asm__("s_082afa14");
extern const char msg_resultFailed[] __asm__("s_082afa60");
extern const char key_storageType[] __asm__("s_082aeb40");
extern const char msg_initStorageFailed[] __asm__("s_082afab0");
extern const char key_deviceId[] __asm__("s_082afb14");
extern const char msg_initDeviceFailed[] __asm__("s_082afb20");
extern const char msg_noDeviceIds[] __asm__("s_082afb80");
extern const char msg_storageFailed[] __asm__("s_082afbcc");
extern const char msg_appendListFailed[] __asm__("s_082afc20");
extern const char msg_appendFailed[] __asm__("s_082afc7c");
extern const char key_result[] __asm__("s_082aed98");
extern const char msg_appendResultFailed[] __asm__("s_082afcd0");
extern const char msg_sendFailed[] __asm__("s_082afd30");

int SMS_GetAvailableStorages_SysCallResp(struct SMS *m, void *pCallGCFStruct,
                                         struct SMS_storageDevice *pStorageDeviceID, unsigned int count,
                                         const int result) __asm__("FUN_08098868");

int SMS_GetAvailableStorages_SysCallResp(struct SMS *m, void *pCallGCFStruct,
                                         struct SMS_storageDevice *pStorageDeviceID, unsigned int count,
                                         const int result)
{
    int ret = 0;
    const char *str = 0;
    const char *resultStr = str_systemError;
    void *storages = 0;
    void *devices = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCall);
    } else {
        if (SmsResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_resultFailed);
        }
        if (GCFStruct_InitListFV(&storages, key_storageType) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_initStorageFailed);
        }
        if (GCFStruct_InitListFV(&devices, key_deviceId) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_initDeviceFailed);
        }
        if (result == 1 && ret == 0) {
            if (pStorageDeviceID == 0 && count != 0) {
                ret = 1;
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_noDeviceIds);
            } else {
                for (;; i++) {
                    if (i >= count)
                        break;
                    if (SmsStorage_toStr(pStorageDeviceID[i].storage, &str) != 0) {
                        i = count;
                        resultStr = str_systemError;
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_storageFailed);
                    } else if (GCFStruct_AppendIdentListFV(storages, str) != 0) {
                        resultStr = str_systemError;
                        i = count;
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendListFailed);
                    } else if (GCFStruct_AppendIntListFV(devices, pStorageDeviceID[i].deviceId) != 0) {
                        i = 4;
                        resultStr = str_systemError;
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendListFailed);
                    }
                }
            }
        }
        if (storages != 0 && GCFStruct_AppendFV(pCallGCFStruct, storages) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_appendFailed);
        }
        if (devices != 0 && GCFStruct_AppendFV(pCallGCFStruct, devices) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_appendFailed);
        }
        if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendResultFailed);
        }
        if (CDispatcher_SendGCFStruct2Router(m->owner, pCallGCFStruct) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
