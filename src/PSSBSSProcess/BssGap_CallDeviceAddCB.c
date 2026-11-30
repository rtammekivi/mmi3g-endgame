/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x280 - 0x24];
    struct BssMsg addMsg;
    void *addReq;
    void *addTimer;
    char addAddr[18];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_inval_comp[] __asm__("s_08364008");
extern const char s_inval_call[] __asm__("s_08364038");
extern const char s_busy[] __asm__("s_08364068");
extern const char s_create[] __asm__("s_08364098");
extern const char s_hci[] __asm__("s_083640c4");
extern const char s_getstring[] __asm__("s_083640fc");
extern const char s_toolong[] __asm__("s_0836414c");
extern const char s_sendmsg[] __asm__("s_08364184");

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
int BssGap_RespDeviceAdd(const char *error) __asm__("FUN_081aab94");
void BssGap_TimeoutDeviceAdd(void *ud) __asm__("FUN_081ae470");
void BssGap_ExecDeviceAdd(struct BssMsg *m) __asm__("FUN_081ae4ac");

int BssGap_CallDeviceAddCB(struct BssGap *g, void *req) __asm__("FUN_081ae51c");

int BssGap_CallDeviceAddCB(struct BssGap *g, void *req)
{
    const char *addr = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->addReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->addReq, BssGap_TimeoutDeviceAdd, g, 10, &g->addTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespDeviceAdd(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getstring);
        BssGap_RespDeviceAdd(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(addr) > 17) {
        CDispatcher_SendError2Router(g->owner, s_toolong);
        BssGap_RespDeviceAdd(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        StarRec_PAL_strcpy(g->addAddr, addr);
        g->addMsg.arg = g;
        g->addMsg.fn = BssGap_ExecDeviceAdd;
        if (BSS_SendMsg(&g->addMsg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespDeviceAdd(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
