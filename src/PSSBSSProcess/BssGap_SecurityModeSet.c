/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};


struct SecPair {
    int a;
    int b;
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
    struct BssMsg secMsg;
    void *secCall;
    void *secTimer;
    struct SecPair sec;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

extern const char s_es_msg[] __asm__("s_08360bcc");
extern const char s_es_ud[] __asm__("s_08360bfc");
extern const char s_es_bdm[] __asm__("s_08360c28");
extern const char s_es_write[] __asm__("s_08360c54");
extern const char s_cs_inval_comp[] __asm__("s_08360c80");
extern const char s_cs_inval_call[] __asm__("s_08360cb4");
extern const char s_cs_busy[] __asm__("s_08360cec");
extern const char s_cs_reset[] __asm__("s_08360d20");
extern const char s_cs_create[] __asm__("s_08360d6c");
extern const char s_cs_hci[] __asm__("s_08360da0");
extern const char s_security_mode[] __asm__("s_08360de0");
extern const char s_cs_getident[] __asm__("s_08360df0");
extern const char s_LEVEL2[] __asm__("s_08360e50");
extern const char s_LEVEL3[] __asm__("s_08360e70");
extern const char s_cs_value[] __asm__("s_08360e90");
extern const char s_cs_send[] __asm__("s_08360edc");

struct BdmSecMsg {
    int type;
    void (*cb)(void);
    struct BssGap *ctx;
    struct SecPair sec;
    int pad[4];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespSecurityModeSet(const char *error) __asm__("FUN_081aa860");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ctx), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_TimeoutSecurityModeSet(void *ud) __asm__("FUN_081ac5e4");

void BssGap_ExecSecurityModeSet(struct BssMsg *m) __asm__("FUN_081ac620");
int BssGap_CallSecurityModeSetCB(struct BssGap *g, void *req) __asm__("FUN_081ac6c4");

void BssGap_ExecSecurityModeSet(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmSecMsg msg;
    int a, b;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_es_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_es_ud);
        return;
    }
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_es_bdm);
    } else {
        msg.type = 6;
        msg.cb = BssGap_BdmCallback;
        msg.ctx = g;
        a = g->sec.a;
        b = g->sec.b;
        msg.sec.a = a;
        msg.sec.b = b;
        if (io_write(g->bdm, &msg, 0) == 0)
            return;
        CDispatcher_SendError2Router(g->owner, s_es_write);
    }
    BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
}

int BssGap_CallSecurityModeSetCB(struct BssGap *g, void *req)
{
    const char *val = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cs_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cs_inval_call);
    else if (g->secCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cs_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cs_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->secCall, BssGap_TimeoutSecurityModeSet, g, 10, &g->secTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_cs_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cs_hci);
        BssGap_RespSecurityModeSet(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetIdentifier(req, s_security_mode, &val) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cs_getident);
        BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(val, s_LEVEL2) != 0
               && StarRec_PAL_strcmp(val, s_LEVEL3) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cs_value);
        BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
    } else {
        bssgap.f20 = 1;
        if (StarRec_PAL_strcmp(val, s_LEVEL2) == 0) {
            bssgap.sec.a = 0;
            bssgap.sec.b = 0;
        } else if (StarRec_PAL_strcmp(val, s_LEVEL3) == 0) {
            bssgap.sec.a = 1;
            bssgap.sec.b = 1;
        }
        bssgap.secMsg.fn = BssGap_ExecSecurityModeSet;
        bssgap.secMsg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.secMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_cs_send);
            BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
