/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x5e0 - 0x24];
    void *historyRemoveCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service[] __asm__("s_08366818");
extern const char s_hr_inval_comp[] __asm__("s_08367744");
extern const char s_hr_inval_call[] __asm__("s_08367784");
extern const char s_hr_create[] __asm__("s_083677c8");
extern const char s_hr_hci[] __asm__("s_08367814");
extern const char s_hr_address[] __asm__("s_08367860");
extern const char s_hr_service[] __asm__("s_083678c0");
extern const char s_hr_delete[] __asm__("s_08367920");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int CH_deleteDevice(const char *address, const char *service) __asm__("FUN_081e10fc");
int BssGap_RespConnectionHistoryEntryRemove(const char *error) __asm__("FUN_081b1160");

int BssGap_CallConnectionHistoryEntryRemoveCB(struct BssGap *g, void *req) __asm__("FUN_081b11c4");

int BssGap_CallConnectionHistoryEntryRemoveCB(struct BssGap *g, void *req)
{
    const char *address = 0;
    const char *service = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_hr_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_hr_inval_call);
    else if (GCFStruct_CreateRespHeader(req, &bssgap.historyRemoveCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_hr_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hr_hci);
        BssGap_RespConnectionHistoryEntryRemove(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(g->owner, s_hr_address);
        BssGap_RespConnectionHistoryEntryRemove(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_service, &service) != 0) {
        CDispatcher_SendError2Router(g->owner, s_hr_service);
        BssGap_RespConnectionHistoryEntryRemove(s_GAP_ERROR_DEFAULT);
    } else {
        const char *error = s_GAP_ERROR_NONE;

        g->f20 = 1;
        if (CH_deleteDevice(address, service) != 0) {
            CDispatcher_SendError2Router(g->owner, s_hr_delete);
            error = s_GAP_ERROR_DEFAULT;
        }
        BssGap_RespConnectionHistoryEntryRemove(error);
    }
    BSS_Unlock();
    return 0;
}
