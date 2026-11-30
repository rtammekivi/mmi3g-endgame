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
    char pad24[0x23c - 0x24];
    void *searchReq;
    char pad240[0x528 - 0x240];
    struct BssMsg svcMsg;
    void *svcReq;
    void *svcTimer;
    char svcAddr[1];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_inval_comp[] __asm__("s_08365fe0");
extern const char s_inval_call[] __asm__("s_08366014");
extern const char s_busy[] __asm__("s_0836604c");
extern const char s_search_busy[] __asm__("s_08366080");
extern const char s_create[] __asm__("s_083660c4");
extern const char s_hci[] __asm__("s_083660f8");
extern const char s_getstring[] __asm__("s_08366138");
extern const char s_sendmsg[] __asm__("s_0836618c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
int BssGap_RespServiceListQuery(const char *error, int num, void *list) __asm__("FUN_081af288");
void BssGap_TimeoutServiceListQuery(void *ud) __asm__("FUN_081aff58");
void BssGap_ExecServiceListQuery(struct BssMsg *m) __asm__("FUN_081aff98");
void BssGap_BusyServiceListQuery(void *req) __asm__("FUN_081b0034");

int BssGap_CallServiceListQueryCB(struct BssGap *g, void *req) __asm__("FUN_081b0108");

int BssGap_CallServiceListQueryCB(struct BssGap *g, void *req)
{
    const char *addr = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->svcReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyServiceListQuery(req);
    } else if (g->searchReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_search_busy);
        BssGap_BusyServiceListQuery(req);
    } else if (BSS_CreateResp(req, &g->svcReq, BssGap_TimeoutServiceListQuery, g, 60, &g->svcTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceListQuery(s_GAP_ERROR_STATE, 0, 0);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getstring);
        BssGap_RespServiceListQuery(s_GAP_ERROR_DEFAULT, 0, 0);
    } else {
        g->f20 = 1;
        StarRec_PAL_strcpy(g->svcAddr, addr);
        g->svcMsg.arg = g;
        g->svcMsg.fn = BssGap_ExecServiceListQuery;
        if (BSS_SendMsg(&g->svcMsg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespServiceListQuery(s_GAP_ERROR_DEFAULT, 0, 0);
        }
    }
    BSS_Unlock();
    return 0;
}
