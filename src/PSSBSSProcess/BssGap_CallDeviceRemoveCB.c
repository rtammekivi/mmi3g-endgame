/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=20 */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x2a4 - 0x44];
    struct BssMsg rmMsg;
    void *rmReq;
    void *rmTimer;
    char rmAddr[18];
    char pad2c6[0x58c - 0x2c6];
    void *svcConnReq;
    char pad590[0x59c - 0x590];
    void *svcDiscReq;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_inval_comp[] __asm__("s_08364288");
extern const char s_inval_call[] __asm__("s_083642b8");
extern const char s_busy[] __asm__("s_083642ec");
extern const char s_conn_busy[] __asm__("s_0836431c");
extern const char s_disc_busy[] __asm__("s_0836435c");
extern const char s_reset[] __asm__("s_083643a0");
extern const char s_create[] __asm__("s_083643e8");
extern const char s_hci[] __asm__("s_08364418");
extern const char s_getstring[] __asm__("s_08364454");
extern const char s_toolong[] __asm__("s_083644a4");
extern const char s_sendmsg[] __asm__("s_083644dc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespDeviceRemove(const char *error) __asm__("FUN_081aac3c");
void BssGap_TimeoutDeviceRemove(void *ud) __asm__("FUN_081ae688");
void BssGap_ExecDeviceRemove(struct BssMsg *m) __asm__("FUN_081ae6c4");

int BssGap_CallDeviceRemoveCB(struct BssGap *g, void *req) __asm__("FUN_081ae760");

int BssGap_CallDeviceRemoveCB(struct BssGap *g, void *req)
{
    const char *addr = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->rmReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->svcConnReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_conn_busy);
        BssGap_BusyCommon(req);
    } else if (g->svcDiscReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_disc_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->rmReq, BssGap_TimeoutDeviceRemove, g, 10, &g->rmTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespDeviceRemove(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getstring);
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(addr) > 17) {
        CDispatcher_SendError2Router(g->owner, s_toolong);
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        StarRec_PAL_strcpy(g->rmAddr, addr);
        g->rmMsg.arg = g;
        g->rmMsg.fn = BssGap_ExecDeviceRemove;
        if (BSS_SendMsg(&g->rmMsg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
