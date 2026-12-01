/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
};

struct DD_storageDevice {
    int storage;
    int deviceId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_badCall[] __asm__("s_0829c974");
extern const char msg_resultFailed[] __asm__("s_0829c9c8");
extern const char key_storageType[] __asm__("s_0829c648");
extern const char msg_initStorageFailed[] __asm__("s_0829ca24");
extern const char key_deviceId[] __asm__("s_0829c6c0");
extern const char msg_initDeviceFailed[] __asm__("s_0829ca8c");
extern const char msg_noDeviceIds[] __asm__("s_0829caf4");
extern const char msg_storageFailed[] __asm__("s_0829cb48");
extern const char msg_appendIdentFailed[] __asm__("s_0829cba4");
extern const char msg_appendIntFailed[] __asm__("s_0829cc08");
extern const char msg_appendFailed[] __asm__("s_0829cc6c");
extern const char key_result[] __asm__("s_0829bd9c");
extern const char msg_appendResultFailed[] __asm__("s_0829ccc8");
extern const char msg_sendFailed[] __asm__("s_0829cd30");

int DeviceData_GetAvailableStorages_SysCallResp(struct DeviceData *m, void *pCallGCFStruct,
                                                struct DD_storageDevice *pStorageDeviceID, unsigned int count,
                                                const int result) __asm__("FUN_0808aca4");

int DeviceData_GetAvailableStorages_SysCallResp(struct DeviceData *m, void *pCallGCFStruct,
                                                struct DD_storageDevice *pStorageDeviceID, unsigned int count0,
                                                const int result)
{
    register unsigned int count __asm__("r13") = count0;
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
        if (DdResult_toStr(result, &resultStr) != 0) {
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
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_noDeviceIds);
            } else if (pStorageDeviceID != 0) {
                for (; i < count && ret == 0; i++) {
                    if (DdStorage_toStr(pStorageDeviceID[i].storage, &str) != 0) {
                        ret = 1;
                        resultStr = str_systemError;
                        CDispatcher_SendError2Router(m->owner, msg_storageFailed);
                    } else if (GCFStruct_AppendIdentListFV(storages, str) != 0) {
                        ret = 1;
                        resultStr = str_systemError;
                        CDispatcher_SendError2Router(m->owner, msg_appendIdentFailed);
                    } else if (GCFStruct_AppendIntListFV(devices, pStorageDeviceID[i].deviceId) != 0) {
                        resultStr = str_systemError;
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendIntFailed);
                    }
                }
            }
        }
        if (storages != 0 && GCFStruct_AppendFV(pCallGCFStruct, storages) != 0) {
            GCFStruct_FreeFV(storages);
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_appendFailed);
        }
        if (devices != 0 && GCFStruct_AppendFV(pCallGCFStruct, devices) != 0) {
            GCFStruct_FreeFV(devices);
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
    return ret;
}
