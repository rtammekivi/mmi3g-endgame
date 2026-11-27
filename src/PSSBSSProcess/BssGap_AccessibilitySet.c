/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};


struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x1ac - 0x44];
    struct BssMsg accMsg;
    void *accCall;
    void *accTimer;
    int accMode;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_ea_msg[] __asm__("s_0836083c");
extern const char s_ea_ud[] __asm__("s_0836086c");
extern const char s_ea_bdm[] __asm__("s_08360898");
extern const char s_ea_write[] __asm__("s_083608c4");
extern const char s_ca_inval_comp[] __asm__("s_083608f0");
extern const char s_ca_inval_call[] __asm__("s_08360924");
extern const char s_ca_busy[] __asm__("s_0836095c");
extern const char s_ca_reset[] __asm__("s_08360990");
extern const char s_ca_create[] __asm__("s_083609dc");
extern const char s_ca_hci[] __asm__("s_08360a10");
extern const char s_accessibility[] __asm__("s_08360a50");
extern const char s_ca_getident[] __asm__("s_08360a60");
extern const char s_ACC_NONE[] __asm__("s_08360ac0");
extern const char s_ACC_GENERAL[] __asm__("s_08360adc");
extern const char s_ACC_CONN[] __asm__("s_08360afc");
extern const char s_ca_value[] __asm__("s_08360b24");
extern const char s_ca_send[] __asm__("s_08360b70");

struct BdmAccMsg {
    int type;
    void (*cb)(void);
    struct BssGap *ctx;
    int mode;
    int pad[5];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespAccessibilitySet(const char *error) __asm__("FUN_081aa7c4");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ctx), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_TimeoutAccessibilitySet(void *ud) __asm__("FUN_081ac340");

void BssGap_ExecAccessibilitySet(struct BssMsg *m) __asm__("FUN_081ac37c");
int BssGap_CallAccessibilitySetCB(struct BssGap *g, void *req) __asm__("FUN_081ac418");

void BssGap_ExecAccessibilitySet(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmAccMsg msg;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_ea_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_ea_ud);
        return;
    }
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_ea_bdm);
    } else {
        msg.type = 3;
        msg.ctx = g;
        msg.cb = BssGap_BdmCallback;
        msg.mode = g->accMode;
        if (io_write(g->bdm, &msg, 0) == 0)
            return;
        CDispatcher_SendError2Router(g->owner, s_ea_write);
    }
    BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
}

int BssGap_CallAccessibilitySetCB(struct BssGap *g, void *req)
{
    const char *val = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ca_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_ca_inval_call);
    else if (g->accCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_ca_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_ca_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->accCall, BssGap_TimeoutAccessibilitySet, g, 10, &g->accTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_ca_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_ca_hci);
        BssGap_RespAccessibilitySet(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetIdentifier(req, s_accessibility, &val) != 0) {
        CDispatcher_SendError2Router(g->owner, s_ca_getident);
        BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(val, s_ACC_NONE) != 0
               && StarRec_PAL_strcmp(val, s_ACC_GENERAL) != 0
               && StarRec_PAL_strcmp(val, s_ACC_CONN) != 0) {
        CDispatcher_SendError2Router(g->owner, s_ca_value);
        BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
    } else {
        bssgap.f20 = 1;
        if (StarRec_PAL_strcmp(val, s_ACC_NONE) == 0)
            bssgap.accMode = 2;
        else if (StarRec_PAL_strcmp(val, s_ACC_GENERAL) == 0)
            bssgap.accMode = 0;
        else if (StarRec_PAL_strcmp(val, s_ACC_CONN) == 0)
            bssgap.accMode = 3;
        bssgap.accMsg.fn = BssGap_ExecAccessibilitySet;
        bssgap.accMsg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.accMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_ca_send);
            BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
