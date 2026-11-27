/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSInst {
    void *owner;
};

struct SMSEvent {
    struct SMSInst *inst;
    int value;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int SmsAvail_toStr(int v, const char **out) __asm__("FUN_08097b0c");

extern const char msg_toStr_failed[] __asm__("s_082ab9ec");
extern const char key_availability_state[] __asm__("s_082aba40");
extern const char msg_append_failed[] __asm__("s_082aba54");

int sSMS_Availability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0809614c");

int sSMS_Availability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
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
    else if (SmsAvail_toStr(pEvent->value, &str) == 1)
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_toStr_failed);
    else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_availability_state, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_failed);
    }
    return ret;
}
