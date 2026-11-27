/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDInst {
    void *owner;
};

struct DDEvent {
    struct DDInst *inst;
    int storageType;
    int deviceId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");

extern const char msg_storage_failed[] __asm__("s_08295eac");
extern const char key_storage_type[] __asm__("s_08295f0c");
extern const char msg_append_storage_failed[] __asm__("s_08295f1c");
extern const char key_device_id[] __asm__("s_08295f8c");
extern const char msg_append_device_failed[] __asm__("s_08295f98");

int sDD_SimuCallstackChanged_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08087f50");

int sDD_SimuCallstackChanged_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct DDEvent *pEvent = pData;
    int ret = 0;
    const char *str = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (DdStorage_toStr(pEvent->storageType, &str) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_storage_failed);
    } else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_storage_type, str) != 0)
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_storage_failed);
    else if (GCFStruct_AppendIntFV(pEvntGCFStruct, key_device_id, pEvent->deviceId) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_device_failed);
    }
    return ret;
}
