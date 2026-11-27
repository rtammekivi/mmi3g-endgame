/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDynInst {
    void *owner;
};

struct VCardDynEvent {
    struct VCardDynInst *inst;
    int info;
    int nOfVcards;
    int nOfUnknown;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int VcardImport_toStr(int v, const char **out) __asm__("FUN_080a0810");

extern const char msg_info_failed[] __asm__("s_082b9fa8");
extern const char key_info[] __asm__("s_082ba004");
extern const char msg_append_info_failed[] __asm__("s_082ba00c");
extern const char key_n_of_vcards[] __asm__("s_082ba074");
extern const char msg_append_vcards_failed[] __asm__("s_082ba080");
extern const char key_n_of_unknown[] __asm__("s_082ba0ec");
extern const char msg_append_unknown_failed[] __asm__("s_082ba0fc");

int sVCardDyn_ImportCompleted_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0809f338");

int sVCardDyn_ImportCompleted_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct VCardDynEvent *pEvent = pData;
    int ret = 0;
    const char *str = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (VcardImport_toStr(pEvent->info, &str) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_info_failed);
    } else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_info, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_info_failed);
    } else if (GCFStruct_AppendIntFV(pEvntGCFStruct, key_n_of_vcards, pEvent->nOfVcards) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_vcards_failed);
    } else if (GCFStruct_AppendIntFV(pEvntGCFStruct, key_n_of_unknown, pEvent->nOfUnknown) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_unknown_failed);
    }
    return ret;
}
