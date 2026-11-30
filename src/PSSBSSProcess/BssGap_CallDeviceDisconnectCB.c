/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGapDev {
    int f00;
    int f04;
    struct BssGapCall conn;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    void *bdm;
    char pad18[0x1c - 0x18];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x20c - 0x44];
    struct BssGapDev dev;
    struct BssGapDev dev2;
};

struct BdmMsg {
    int type;
    const char *addr;
    int f08;
    int f0c;
    char pad10[0x24 - 0x10];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_inval_comp[] __asm__("s_083649b0");
extern const char s_inval_call[] __asm__("s_083649e4");
extern const char s_busy[] __asm__("s_08364a1c");
extern const char s_reset[] __asm__("s_08364a50");
extern const char s_create[] __asm__("s_08364a9c");
extern const char s_hci[] __asm__("s_08364ad0");
extern const char s_getstring[] __asm__("s_08364b10");
extern const char s_bdm[] __asm__("s_08364b64");
extern const char s_write[] __asm__("s_08364ba4");
extern const char s_exec[] __asm__("s_08364bd0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGapDev *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_DoneDeviceDisconnect(struct BssGapDev *d, const char *error) __asm__("FUN_081aebfc");
void BssGap_TimeoutDeviceDisconnect(struct BssGapDev *ud) __asm__("FUN_081aec68");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");

int BssGap_CallDeviceDisconnectCB(struct BssGap *g, void *req) __asm__("FUN_081aecb8");

static int ExecDeviceDisconnect(struct BssGapDev *d, const char *addr)
{
    struct BdmMsg msg;
    int ok = 0;

    msg.type = 18;
    msg.addr = addr;
    msg.f08 = 19;
    msg.f0c = 1;
    if (bssgap.bdm == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_bdm);
        BssGap_DoneDeviceDisconnect(d, s_GAP_ERROR_DEFAULT);
    } else if (io_write(bssgap.bdm, &msg, 0) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_write);
        BssGap_DoneDeviceDisconnect(d, s_GAP_ERROR_DEFAULT);
    } else
        ok = 1;
    return ok;
}

int BssGap_CallDeviceDisconnectCB(struct BssGap *g, void *req)
{
    const char *addr = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->dev2.conn.call != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->dev2.conn.call, BssGap_TimeoutDeviceDisconnect, g, 90, &g->dev2.conn.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_DoneDeviceDisconnect(&g->dev2, s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getstring);
        BssGap_DoneDeviceDisconnect(&g->dev2, s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        if (!ExecDeviceDisconnect(&g->dev2, addr))
            CDispatcher_SendError2Router(bssgap.owner, s_exec);
    }
    BSS_Unlock();
    return 0;
}
