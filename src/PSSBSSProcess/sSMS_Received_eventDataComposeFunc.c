/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSInst {
    void *owner;
};

struct SMSEvent {
    struct SMSInst *inst;
    int index;
    int storageType;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");

extern const char key_index[] __asm__("s_082ab17c");
extern const char msg_append_index_failed[] __asm__("s_082abb14");
extern const char msg_storage_failed[] __asm__("s_082abb74");
extern const char key_storage_type[] __asm__("s_082abbc0");
extern const char msg_append_storage_failed[] __asm__("s_082abbd0");

int sSMS_Received_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08096240");

int sSMS_Received_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct SMSEvent *pEvent = pData;
    int ret = 0;
    const char *str = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pEvntGCFStruct, key_index, pEvent->index) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_index_failed);
    } else if (SmsStorage_toStr(pEvent->storageType, &str) == 1)
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_storage_failed);
    else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_storage_type, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_storage_failed);
    }
    return ret;
}
