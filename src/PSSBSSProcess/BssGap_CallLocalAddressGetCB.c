/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssGapCall {
    struct Gcf *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x8c - 0x44];
    struct BssMsg localAddrMsg;
    struct BssGapCall localAddr;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_ca_inval_comp[] __asm__("s_08360260");
extern const char s_ca_inval_call[] __asm__("s_08360294");
extern const char s_ca_busy[] __asm__("s_083602cc");
extern const char s_ca_reset[] __asm__("s_08360300");
extern const char s_ca_create[] __asm__("s_0836034c");
extern const char s_ca_hci[] __asm__("s_08360380");
extern const char s_ca_send[] __asm__("s_083603c0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int BSS_CreateResp(void *req, struct Gcf **resp, void (*cb)(void *ud), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214");
void BssGap_TimeoutLocalAddressGet(void *ud) __asm__("FUN_081abd74");
void BssGap_ExecLocalAddressGet(void *m) __asm__("FUN_081abdb0");
void BssGap_BusyLocalAddressGet(void *req) __asm__("FUN_081abe44");

int BssGap_CallLocalAddressGetCB(struct BssGap *g, void *req) __asm__("FUN_081abec8");

int BssGap_CallLocalAddressGetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ca_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_ca_inval_call);
    else if (g->localAddr.call != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_ca_busy);
        BssGap_BusyLocalAddressGet(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_ca_reset);
        BssGap_BusyLocalAddressGet(req);
    } else if (!BSS_CreateResp(req, &g->localAddr.call, BssGap_TimeoutLocalAddressGet, g, 10, &g->localAddr.timer))
        CDispatcher_SendError2Router(g->owner, s_ca_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_ca_hci);
        BssGap_RespLocalAddressGet(s_GAP_ERROR_STATE, 0);
    } else {
        g->f20 = 1;
        g->localAddrMsg.fn = BssGap_ExecLocalAddressGet;
        g->localAddrMsg.arg = g;
        if (!BSS_SendMsg(&g->localAddrMsg)) {
            CDispatcher_SendError2Router(g->owner, s_ca_send);
            BssGap_RespLocalAddressGet(s_GAP_ERROR_DEFAULT, 0);
        }
    }
    BSS_Unlock();
    return 0;
}
