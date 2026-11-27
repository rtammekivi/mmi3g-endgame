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
    char pad24[0x7c - 0x24];
    struct BssMsg versionMsg;
    struct BssGapCall version;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_sw_version[] __asm__("s_0835ef90");
extern const char s_stack_manufacturer[] __asm__("s_0835eff0");
extern const char s_stack_sw_version[] __asm__("s_0835f060");
extern const char s_baseband_hw_version[] __asm__("s_0835f0d0");
extern const char s_baseband_sw_version[] __asm__("s_0835f144");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_cv_inval_comp[] __asm__("s_0835f2a0");
extern const char s_cv_inval_call[] __asm__("s_0835f2d0");
extern const char s_cv_busy[] __asm__("s_0835f300");
extern const char s_bv_create[] __asm__("s_0835f330");
extern const char s_bv_sw[] __asm__("s_0835f368");
extern const char s_bv_stack_man[] __asm__("s_0835f3bc");
extern const char s_bv_stack_sw[] __asm__("s_0835f418");
extern const char s_bv_bb_hw[] __asm__("s_0835f474");
extern const char s_bv_bb_sw[] __asm__("s_0835f4d4");
extern const char s_bv_common[] __asm__("s_0835f534");
extern const char s_cv_create[] __asm__("s_0835f55c");
extern const char s_cv_hci[] __asm__("s_0835f58c");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_cv_send[] __asm__("s_0835f5dc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendStringFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(struct Gcf **gcf, const char *error) __asm__("FUN_081aa30c");
int BSS_CreateResp(void *req, struct Gcf **resp, void (*cb)(void *ud), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespVersionGet(const char *error, const char *sw, const char *stackMan, const char *stackSw,
                          const char *bbHw, const char *bbSw) __asm__("FUN_081ab2e0");
void BssGap_TimeoutVersionGet(void *ud) __asm__("FUN_081ab424");
void BssGap_ExecVersionGet(void *m) __asm__("FUN_081ab474");

int BssGap_CallVersionGetCB(struct BssGap *g, void *req) __asm__("FUN_081ab4e8");

static void BusyVersionGet(struct BssGap *g, void *req)
{
    struct Gcf *resp = 0;
    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_create);
    else if (GCFStruct_AppendStringFV(g->version.call, s_sw_version, s_empty) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_sw);
    else if (GCFStruct_AppendStringFV(g->version.call, s_stack_manufacturer, s_empty) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_stack_man);
    else if (GCFStruct_AppendStringFV(g->version.call, s_stack_sw_version, s_empty) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_stack_sw);
    else if (GCFStruct_AppendStringFV(g->version.call, s_baseband_hw_version, s_empty) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_bb_hw);
    else if (GCFStruct_AppendStringFV(g->version.call, s_baseband_sw_version, s_empty) != 0)
        CDispatcher_SendError2Router(g->owner, s_bv_bb_sw);
    else if (!BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY))
        CDispatcher_SendError2Router(g->owner, s_bv_common);
}

int BssGap_CallVersionGetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cv_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cv_inval_call);
    else if (g->version.call != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cv_busy);
        BusyVersionGet(g, req);
    } else if (!BSS_CreateResp(req, &g->version.call, BssGap_TimeoutVersionGet, g, 10, &g->version.timer))
        CDispatcher_SendError2Router(g->owner, s_cv_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cv_hci);
        BssGap_RespVersionGet(s_GAP_ERROR_STATE, s_empty, s_empty, s_empty, s_empty, s_empty);
    } else {
        g->f20 = 1;
        g->versionMsg.fn = BssGap_ExecVersionGet;
        g->versionMsg.arg = g;
        if (!BSS_SendMsg(&g->versionMsg)) {
            CDispatcher_SendError2Router(g->owner, s_cv_send);
            BssGap_RespVersionGet(s_GAP_ERROR_DEFAULT, s_empty, s_empty, s_empty, s_empty, s_empty);
        }
    }
    BSS_Unlock();
    return 0;
}
