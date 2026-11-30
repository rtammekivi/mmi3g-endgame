/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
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
extern const char msg_badCall[] __asm__("s_082afd94");
extern const char msg_resultFailed[] __asm__("s_082afde0");
extern const char key_storageType[] __asm__("s_082aeb40");
extern const char msg_initStorageFailed[] __asm__("s_082afe30");
extern const char key_deviceId[] __asm__("s_082afb14");
extern const char msg_initDeviceFailed[] __asm__("s_082afe9c");
extern const char msg_badStorageTypes[] __asm__("s_082afefc");
extern const char msg_storageFailed[] __asm__("s_082aff48");
extern const char msg_appendListFailed[] __asm__("s_082affa0");
extern const char msg_appendFailed[] __asm__("s_082afffc");
extern const char key_result[] __asm__("s_082aed98");
extern const char msg_appendResultFailed[] __asm__("s_082b0050");
extern const char msg_sendFailed[] __asm__("s_082b00b0");

int SMS_GetSupportedStorages_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                         int *pStorageTypes, int *const pDeviceIds) __asm__("FUN_08098a6c");

int SMS_GetSupportedStorages_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                         int *pStorageTypes, int *const pDeviceIds)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    const char *str = 0;
    void *storages = 0;
    void *devices = 0;
    unsigned int i = 0;

    ret = 1;
    if (m != 0) {
        if (pCallGCFStruct == 0) {
            CDispatcher_SendError2Router(m->owner, msg_badCall);
        } else {
            if (SmsResult_toStr(result, &resultStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_resultFailed);
            if (GCFStruct_InitListFV(&storages, key_storageType) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_initStorageFailed);
            }
            if (GCFStruct_InitListFV(&devices, key_deviceId) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_initDeviceFailed);
            }
            if (result == 1) {
                if (pStorageTypes == 0) {
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(m->owner, msg_badStorageTypes);
                } else {
                    for (; i < 4; i++) {
                        if (pStorageTypes[i] == 1) {
                            if (SmsStorage_toStr(i, &str) != 0) {
                                i = 4;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(m->owner, msg_storageFailed);
                            } else if (GCFStruct_AppendIdentListFV(storages, str) != 0
                                       || GCFStruct_AppendIntListFV(devices, pDeviceIds[i]) != 0) {
                                resultStr = str_systemError;
                                i = 4;
                                CDispatcher_SendError2Router(m->owner, msg_appendListFailed);
                            }
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(pCallGCFStruct, storages) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            }
            if (GCFStruct_AppendFV(pCallGCFStruct, devices) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            }
            if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_result, resultStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_appendResultFailed);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(m->owner, pCallGCFStruct) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
