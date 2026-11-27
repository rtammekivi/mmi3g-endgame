/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x1a8 - 0x44];
    void *codCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_cc_inval_comp[] __asm__("s_083606a0");
extern const char s_cc_inval_call[] __asm__("s_083606d4");
extern const char s_cc_busy[] __asm__("s_0836070c");
extern const char s_cc_reset[] __asm__("s_08360740");
extern const char s_cc_create[] __asm__("s_0836078c");
extern const char s_cc_hci[] __asm__("s_083607cc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespClassOfDeviceSet(const char *error) __asm__("FUN_081aa760");

int BssGap_CallClassOfDeviceSetCB(struct BssGap *g, void *req) __asm__("FUN_081ac254");

int BssGap_CallClassOfDeviceSetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cc_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cc_inval_call);
    else if (g->codCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cc_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cc_reset);
        BssGap_BusyCommon(req);
    } else if (GCFStruct_CreateRespHeader(req, &g->codCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_cc_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cc_hci);
        BssGap_RespClassOfDeviceSet(s_GAP_ERROR_STATE);
    } else {
        g->f20 = 1;
        BssGap_RespClassOfDeviceSet(s_GAP_ERROR_NONE);
    }
    BSS_Unlock();
    return 0;
}
