/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x5d4 - 0x24];
    void *dbStoreCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_ds_inval_comp[] __asm__("s_08367434");
extern const char s_ds_inval_call[] __asm__("s_08367468");
extern const char s_ds_create[] __asm__("s_0836749c");
extern const char s_ds_hci[] __asm__("s_083674d8");
extern const char s_ds_state[] __asm__("s_08367514");
extern const char s_ds_store[] __asm__("s_08367560");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_GetState(void) __asm__("FUN_081a8e6c");
int hist_save(void) __asm__("FUN_081e1770");
int BssGap_RespDatabaseStore(const char *error) __asm__("FUN_081b0ee8");

int BssGap_CallDatabaseStoreCB(struct BssGap *g, void *req) __asm__("FUN_081b0f4c");

int BssGap_CallDatabaseStoreCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ds_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_ds_inval_call);
    else if (GCFStruct_CreateRespHeader(req, &bssgap.dbStoreCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_ds_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_ds_hci);
        BssGap_RespDatabaseStore(s_GAP_ERROR_STATE);
    } else if (BSS_GetState() != 2) {
        CDispatcher_SendError2Router(g->owner, s_ds_state);
        BssGap_RespDatabaseStore(s_GAP_ERROR_STATE);
    } else {
        g->f20 = 1;
        if (hist_save() == 1)
            BssGap_RespDatabaseStore(s_GAP_ERROR_NONE);
        else {
            CDispatcher_SendError2Router(g->owner, s_ds_store);
            BssGap_RespDatabaseStore(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
