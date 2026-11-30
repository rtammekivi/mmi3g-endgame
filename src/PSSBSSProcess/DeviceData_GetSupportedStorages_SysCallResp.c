/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_badCall[] __asm__("s_0829c598");
extern const char msg_resultFailed[] __asm__("s_0829c5ec");
extern const char key_storageType[] __asm__("s_0829c648");
extern const char msg_initStorageFailed[] __asm__("s_0829c658");
extern const char key_deviceId[] __asm__("s_0829c6c0");
extern const char msg_initDeviceFailed[] __asm__("s_0829c6cc");
extern const char msg_badStorageTypes[] __asm__("s_0829c734");
extern const char msg_storageFailed[] __asm__("s_0829c788");
extern const char msg_appendListFailed[] __asm__("s_0829c7e4");
extern const char msg_appendFailed[] __asm__("s_0829c848");
extern const char key_result[] __asm__("s_0829bd9c");
extern const char msg_appendResultFailed[] __asm__("s_0829c8a4");
extern const char msg_sendFailed[] __asm__("s_0829c90c");

int DeviceData_GetSupportedStorages_SysCallResp(struct DeviceData *m, void *pCallGCFStruct, int result,
                                                int *pStorageTypes, int *const pDeviceIds) __asm__("FUN_0808aac4");

int DeviceData_GetSupportedStorages_SysCallResp(struct DeviceData *m, void *pCallGCFStruct, int result,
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
            if (DdResult_toStr(result, &resultStr) != 0)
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
                    for (; i < 15; i++) {
                        if (pStorageTypes[i] == 1) {
                            if (DdStorage_toStr(i, &str) != 0) {
                                i = 15;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(m->owner, msg_storageFailed);
                            } else if (GCFStruct_AppendIdentListFV(storages, str) != 0
                                       || GCFStruct_AppendIntListFV(devices, pDeviceIds ? pDeviceIds[i] : 0) != 0) {
                                resultStr = str_systemError;
                                i = 15;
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
