/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PBInst {
    void *owner;
};

struct PBEvent {
    struct PBInst *inst;
    int value;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PbAvail_toStr(int v, const char **out) __asm__("FUN_0805c58c");

extern const char msg_toStr_failed[] __asm__("s_082533fc");
extern const char key_availability_state[] __asm__("s_08253450");
extern const char msg_append_failed[] __asm__("s_08253464");

int sPB_AvailabilityV2_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08059614");

int sPB_AvailabilityV2_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct PBEvent *pEvent = pData;
    int ret = 0;
    const char *str = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (PbAvail_toStr(pEvent->value, &str) == 1)
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_toStr_failed);
    else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_availability_state, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_failed);
    }
    return ret;
}
