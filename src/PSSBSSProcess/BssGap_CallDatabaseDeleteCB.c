/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x5d8 - 0x04];
    void *dbDeleteCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_dd_inval_comp[] __asm__("s_083675dc");
extern const char s_dd_inval_call[] __asm__("s_08367610");
extern const char s_dd_create[] __asm__("s_08367644");
extern const char s_dd_state[] __asm__("s_08367684");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_GetState(void) __asm__("FUN_081a8e6c");
int history_removeFiles(void) __asm__("FUN_081e1250");
int BssGap_RespDatabaseDelete(const char *error) __asm__("FUN_081b1034");

int BssGap_CallDatabaseDeleteCB(struct BssGap *g, void *req) __asm__("FUN_081b1098");

int BssGap_CallDatabaseDeleteCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_dd_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_dd_inval_call);
    else if (GCFStruct_CreateRespHeader(req, &bssgap.dbDeleteCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_dd_create);
    else if (BSS_GetState() != 1) {
        CDispatcher_SendError2Router(g->owner, s_dd_state);
        BssGap_RespDatabaseDelete(s_GAP_ERROR_STATE);
    } else if (history_removeFiles() != 0)
        BssGap_RespDatabaseDelete(s_GAP_ERROR_DEFAULT);
    else
        BssGap_RespDatabaseDelete(s_GAP_ERROR_NONE);
    BSS_Unlock();
    return 0;
}
