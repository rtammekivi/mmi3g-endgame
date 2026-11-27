/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char key_value[] __asm__("s_08253334");
extern const char msg_append_failed[] __asm__("s_0825333c");

struct PBInst {
    void *owner;
};

struct PBEvent {
    struct PBInst *inst;
    int value;
};

int sPB_EntriesAvailability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0805954c");

int sPB_EntriesAvailability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct PBEvent *pEvent = pData;
    int ret = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pEvntGCFStruct, key_value, pEvent->value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_failed);
    }
    return ret;
}
