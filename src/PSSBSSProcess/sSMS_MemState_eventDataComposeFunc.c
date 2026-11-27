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
int SmsMemstate_toStr(int v, const char **out) __asm__("FUN_08097c08");

extern const char msg_toStr_failed[] __asm__("s_082acf58");
extern const char key_state[] __asm__("s_082acfac");
extern const char msg_append_failed[] __asm__("s_082acfb4");

int sSMS_MemState_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_080976bc");

int sSMS_MemState_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct SMSEvent *pEvent = pData;
    int ret = 0;
    const char *str;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (SmsMemstate_toStr(pEvent->value, &str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_toStr_failed);
    }
    else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_state, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_failed);
    }
    return ret;
}
