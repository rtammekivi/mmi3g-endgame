/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char key_value[] __asm__("s_082b9ee0");
extern const char msg_append_failed[] __asm__("s_082bb13c");

struct VCardDynInst {
    void *owner;
};

struct VCardDynEvent {
    struct VCardDynInst *inst;
    int value;
};

int sVCardDyn_VCardSent_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0809fce0");

int sVCardDyn_VCardSent_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct VCardDynEvent *pEvent = pData;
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
