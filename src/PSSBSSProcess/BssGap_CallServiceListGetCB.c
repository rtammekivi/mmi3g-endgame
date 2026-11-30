/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapListGet {
    char pad00[0x08];
    struct BssMsg msg;
    void *req;
    void *timer;
    char addr[18];
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x4fc - 0x24];
    struct BssGapListGet lg;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_version_list[] __asm__("s_08365204");
extern const char s_inval_comp[] __asm__("s_08365a38");
extern const char s_inval_call[] __asm__("s_08365a6c");
extern const char s_busy[] __asm__("s_08365aa0");
extern const char s_busy_create[] __asm__("s_08365ad4");
extern const char s_busy_init_svc[] __asm__("s_08365b10");
extern const char s_busy_init_ver[] __asm__("s_08365b58");
extern const char s_busy_append_svc[] __asm__("s_08365ba0");
extern const char s_busy_append_ver[] __asm__("s_08365be4");
extern const char s_busy_resp[] __asm__("s_08365c28");
extern const char s_create[] __asm__("s_08365c54");
extern const char s_hci[] __asm__("s_08365c88");
extern const char s_get_address[] __asm__("s_08365cc8");
extern const char s_sendmsg[] __asm__("s_08365d1c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");
int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d) __asm__("FUN_081af7dc");
void BssGap_TimeoutServiceListGet(void *ud) __asm__("FUN_081afc24");
void BssGap_ExecServiceListGet(struct BssMsg *m) __asm__("FUN_081afc70");

int BssGap_CallServiceListGetCB(struct BssGap *g, void *req) __asm__("FUN_081afd48");

static void BusyServiceListGet(void *req)
{
    void *resp = 0;
    void *svc = 0;
    void *ver = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_create);
    else if (GCFStruct_InitListFV(&svc, s_service_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_init_svc);
    else if (GCFStruct_InitListFV(&ver, s_version_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_init_ver);
    else if (GCFStruct_AppendFV(resp, svc) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_append_svc);
    else if (GCFStruct_AppendFV(resp, ver) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_append_ver);
    else if (BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_busy_resp);
}

int BssGap_CallServiceListGetCB(struct BssGap *g, void *req)
{
    const char *addr = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->lg.req != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BusyServiceListGet(req);
    } else if (BSS_CreateResp(req, &g->lg.req, BssGap_TimeoutServiceListGet, g, 10, &g->lg.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceListGet(s_GAP_ERROR_STATE, 0, 0, 0, 0);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_address);
        BssGap_RespServiceListGet(s_GAP_ERROR_DEFAULT, 0, 0, 0, 0);
    } else {
        g->f20 = 1;
        StarRec_PAL_strcpy(g->lg.addr, addr);
        g->lg.msg.arg = g;
        g->lg.msg.fn = BssGap_ExecServiceListGet;
        if (BSS_SendMsg(&g->lg.msg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_sendmsg);
            BssGap_RespServiceListGet(s_GAP_ERROR_DEFAULT, 0, 0, 0, 0);
        }
    }
    BSS_Unlock();
    return 0;
}
