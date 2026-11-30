/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapSvcConn {
    int used;
    const char *device;
    int f08[3];
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    char pad20[0x2c - 0x20];
    int svcCount;
    int connCount;
    struct BssGapSvcConn *svcList;
    char pad38[0x40 - 0x38];
    int resetOngoing;
    char pad44[0x64 - 0x44];
    void *openReq;
    void *openTimer;
    struct BssMsg closeMsg;
    void *closeReq;
    void *closeTimer;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_inval_comp[] __asm__("s_0836989c");
extern const char s_inval_call[] __asm__("s_083698c8");
extern const char s_busy[] __asm__("s_083698f4");
extern const char s_open_busy[] __asm__("s_08369920");
extern const char s_reset[] __asm__("s_08369950");
extern const char s_create[] __asm__("s_08369990");
extern const char s_hci[] __asm__("s_083699b8");
extern const char s_sendmsg[] __asm__("s_083699f0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *g), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespClose(const char *error) __asm__("FUN_081aa628");
void BssGap_TimeoutClose(struct BssGap *g) __asm__("FUN_081ab19c");
void BssGap_ExecClose(struct BssMsg *m) __asm__("FUN_081af8b8");
int BssGap_EvntServiceDisconnect(const char *device, int handle) __asm__("FUN_081b2c64");

int BssGap_CallCloseCB(struct BssGap *g, void *req) __asm__("FUN_081b2ee4");

int BssGap_CallCloseCB(struct BssGap *g, void *req)
{
    int i;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->closeReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->openReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_open_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->closeReq, BssGap_TimeoutClose, g, 30, &g->closeTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespClose(s_GAP_ERROR_DEFAULT);
    } else if (g->connCount > 0) {
        for (i = 0; i < bssgap.svcCount; i++)
            if (bssgap.svcList[i].used != 0)
                BssGap_EvntServiceDisconnect(bssgap.svcList[i].device, i + 1);
    } else {
        g->closeMsg.arg = g;
        g->closeMsg.fn = BssGap_ExecClose;
        if (BSS_SendMsg(&g->closeMsg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespClose(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
