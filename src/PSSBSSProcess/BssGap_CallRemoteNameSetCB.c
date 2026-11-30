/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapNameSet {
    char pad00[0x10];
    struct BssMsg msg;
    void *req;
    void *timer;
    char addr[18];
    char name[249];
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x2bc - 0x44];
    struct BssGapNameSet ns;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_name[] __asm__("s_08360610");
extern const char s_inval_comp[] __asm__("s_08364e50");
extern const char s_inval_call[] __asm__("s_08364e84");
extern const char s_busy[] __asm__("s_08364eb8");
extern const char s_reset[] __asm__("s_08364eec");
extern const char s_create[] __asm__("s_08364f34");
extern const char s_hci[] __asm__("s_08364f64");
extern const char s_get_address[] __asm__("s_08364fa0");
extern const char s_address_long[] __asm__("s_08364ff0");
extern const char s_get_name[] __asm__("s_0836502c");
extern const char s_name_long[] __asm__("s_08365078");
extern const char s_sendmsg[] __asm__("s_083650b0");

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
int BssGap_RespRemoteNameSet(const char *error) __asm__("FUN_081aad48");
void BssGap_TimeoutRemoteNameSet(void *ud) __asm__("FUN_081aef38");
void BssGap_ExecRemoteNameSet(struct BssMsg *m) __asm__("FUN_081aef74");

int BssGap_CallRemoteNameSetCB(struct BssGap *g, void *req) __asm__("FUN_081af008");

static int SendRemoteNameSet(struct BssGapNameSet *ns, struct BssGap *g, const char **addr, const char **name)
{
    StarRec_PAL_strcpy(ns->addr, *addr);
    StarRec_PAL_strcpy(ns->name, *name);
    ns->msg.arg = g;
    ns->msg.fn = BssGap_ExecRemoteNameSet;
    return BSS_SendMsg(&ns->msg);
}

int BssGap_CallRemoteNameSetCB(struct BssGap *g, void *req)
{
    const char *addr = 0;
    const char *name = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->ns.req != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->ns.req, BssGap_TimeoutRemoteNameSet, g, 10, &g->ns.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespRemoteNameSet(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_address);
        BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(addr) > 17) {
        CDispatcher_SendError2Router(g->owner, s_address_long);
        BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_name, &name) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_name);
        BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(name) > 248) {
        CDispatcher_SendError2Router(g->owner, s_name_long);
        BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        if (!SendRemoteNameSet(&g->ns, g, &addr, &name)) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
