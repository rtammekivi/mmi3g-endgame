/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BtDev {
    char pad[0x114];
    unsigned state;
};

struct BdmSearchMsg {
    int type;
    void (*cb)(void);
    struct BssGap *ctx;
    int a;
    int b;
    int c;
    int pad[3];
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
    char pad44[0x22c - 0x44];
    struct BssMsg srchMsg;
    struct BssMsg abrtMsg;
    struct BssCall *srchCall;
    void *srchTimer;
    int srchMode;
    int srchActive;
    int inqA;
    int inqB;
    int numDevices;
    int srchStep;
    char pad25c[0x530 - 0x25c];
    void *svcQueryCall;
};

struct BdmAbortMsg {
    int type;
    void (*cb)(void);
    struct BssGap *ctx;
    int pad[6];
};

struct SdapAbortMsg {
    int type;
    int pad[2];
};

struct BssAbrt {
    int pad[2];
    int id;
};

struct BssCall {
    int pad[2];
    int id;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_bd_create[] __asm__("s_083626b0");
extern const char s_bd_append[] __asm__("s_083626ec");
extern const char s_bd_common[] __asm__("s_08362740");
extern const char s_cd_inval_comp[] __asm__("s_0836276c");
extern const char s_cd_inval_call[] __asm__("s_0836279c");
extern const char s_cd_busy[] __asm__("s_083627d0");
extern const char s_cd_svc_busy[] __asm__("s_08362800");
extern const char s_cd_reset[] __asm__("s_08362844");
extern const char s_cd_create[] __asm__("s_0836288c");
extern const char s_cd_hci[] __asm__("s_083628bc");
extern const char s_search_mode[] __asm__("s_083628f8");
extern const char s_cd_get_mode[] __asm__("s_08362904");
extern const char s_MODE_STANDARD[] __asm__("s_0836295c");
extern const char s_MODE_NAME[] __asm__("s_0836297c");
extern const char s_MODE_PROFILES[] __asm__("s_083629a0");
extern const char s_cd_val_mode[] __asm__("s_083629d0");
extern const char s_max_devices[] __asm__("s_08362a14");
extern const char s_cd_get_max[] __asm__("s_08362a20");
extern const char s_cd_val_max[] __asm__("s_08362a78");
extern const char s_timeout[] __asm__("s_08362ac4");
extern const char s_cd_get_timeout[] __asm__("s_08362acc");
extern const char s_cd_val_timeout[] __asm__("s_08362b20");
extern const char s_cd_send[] __asm__("s_08362b68");
extern const char s_ea_msg[] __asm__("s_08362b94");
extern const char s_ea_ud[] __asm__("s_08362bc8");
extern const char s_ea_bdm[] __asm__("s_08362bf4");
extern const char s_ea_write[] __asm__("s_08362c24");
extern const char s_ea_state[] __asm__("s_08362c54");
extern const char s_ad_inval_comp[] __asm__("s_08362c7c");
extern const char s_ad_inval_abrt[] __asm__("s_08362cac");
extern const char s_ad_not_busy[] __asm__("s_08362cd8");
extern const char s_ad_mismatch[] __asm__("s_08362d04");
extern const char s_ad_reset[] __asm__("s_08362d2c");
extern const char s_ad_send[] __asm__("s_08362d70");
extern const char s_num_devices[] __asm__("s_08362328");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void *call, void (*cb)(void *ctx), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssGap_RespCommon(void *call, const char *error) __asm__("FUN_081aa30c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");

int BssGap_RespDeviceSearch(const char *error, int num) __asm__("FUN_081ad3b0");
void BssGap_TimeoutDeviceSearch(void *ud) __asm__("FUN_081ad47c");
void BssGap_ExecDeviceSearchS1(struct BssMsg *m) __asm__("FUN_081ad6f8");
void BssGap_BusyDeviceSearch(void *req) __asm__("FUN_081ad7b0");
int BssGap_CallDeviceSearchCB(struct BssGap *g, void *req) __asm__("FUN_081ad830");
void BssGap_ExecDeviceSearchAbort(struct BssMsg *m) __asm__("FUN_081ada9c");
int BssGap_AbrtDeviceSearch(struct BssGap *g, struct BssAbrt *abrt) __asm__("FUN_081adb64");

void BssGap_BusyDeviceSearch(void *req)
{
    void *resp = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bd_create);
    else if (GCFStruct_AppendIntFV(resp, s_num_devices, -1) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bd_append);
    else if (BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bd_common);
}

int BssGap_CallDeviceSearchCB(struct BssGap *g, void *req)
{
    const char *mode = 0;
    int *maxDev = 0;
    int *timeout = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cd_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cd_inval_call);
    else if (g->srchCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cd_busy);
        BssGap_BusyDeviceSearch(req);
    } else if (g->svcQueryCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cd_svc_busy);
        BssGap_BusyDeviceSearch(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cd_reset);
        BssGap_BusyDeviceSearch(req);
    } else if (BSS_CreateResp(req, &g->srchCall, BssGap_TimeoutDeviceSearch, g, 300, &g->srchTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_cd_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cd_hci);
        BssGap_RespDeviceSearch(s_GAP_ERROR_STATE, -1);
    } else if (GCFStruct_GetIdentifier(req, s_search_mode, &mode) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cd_get_mode);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (StarRec_PAL_strcmp(mode, s_MODE_STANDARD) != 0
               && StarRec_PAL_strcmp(mode, s_MODE_NAME) != 0
               && StarRec_PAL_strcmp(mode, s_MODE_PROFILES) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cd_val_mode);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (GCFStruct_GetInteger(req, s_max_devices, &maxDev) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cd_get_max);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (*maxDev <= 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cd_val_max);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (GCFStruct_GetInteger(req, s_timeout, &timeout) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cd_get_timeout);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (*timeout <= 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cd_val_timeout);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else {
        bssgap.f20 = 1;
        if (StarRec_PAL_strcmp(mode, s_MODE_STANDARD) == 0)
            bssgap.srchMode = 2;
        else if (StarRec_PAL_strcmp(mode, s_MODE_NAME) == 0)
            bssgap.srchMode = 3;
        else if (StarRec_PAL_strcmp(mode, s_MODE_PROFILES) == 0)
            bssgap.srchMode = 4;
        bssgap.srchMsg.fn = BssGap_ExecDeviceSearchS1;
        bssgap.srchMsg.arg = &bssgap;
        bssgap.inqA = *maxDev;
        bssgap.inqB = *timeout;
        bssgap.numDevices = -1;
        bssgap.srchStep = 0;
        bssgap.srchActive = 1;
        if (BSS_SendMsg(&bssgap.srchMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_cd_send);
            BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
        }
    }
    BSS_Unlock();
    return 0;
}

void BssGap_ExecDeviceSearchAbort(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmAbortMsg msg;
    struct SdapAbortMsg smsg;
    int st;
    int r;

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
        return;
    }
    st = g->srchActive;
    if (st == 1) {
        g->srchMode = st;
        msg.type = st;
        msg.cb = BssGap_BdmCallback;
        msg.ctx = g;
        r = io_write(g->bdm, &msg, 0);
    } else if (st == 2) {
        g->srchMode = 1;
        msg.type = 15;
        r = io_write(g->bdm, &msg, 0);
    } else if (st == 3) {
        g->srchMode = 1;
        bssgap.srchStep = bt_devGetCount();
        smsg.type = 4;
        r = io_write(g->sdap, &smsg, 0);
    } else {
        goto bad;
    }
    if (r != 0)
        CDispatcher_SendError2Router(g->owner, s_ea_write);
    return;
bad:
    CDispatcher_SendError2Router(g->owner, s_ea_state);
}

int BssGap_AbrtDeviceSearch(struct BssGap *g, struct BssAbrt *abrt)
{
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ad_inval_comp);
    else if (abrt == 0)
        CDispatcher_SendError2Router(g->owner, s_ad_inval_abrt);
    else if (g->srchCall == 0)
        CDispatcher_SendError2Router(g->owner, s_ad_not_busy);
    else if (abrt->id != g->srchCall->id)
        CDispatcher_SendError2Router(g->owner, s_ad_mismatch);
    else if (g->resetOngoing != 0)
        CDispatcher_SendError2Router(g->owner, s_ad_reset);
    else {
        g->abrtMsg.fn = BssGap_ExecDeviceSearchAbort;
        g->abrtMsg.arg = g;
        if (BSS_SendMsg(&g->abrtMsg) == 0)
            CDispatcher_SendError2Router(g->owner, s_ad_send);
    }
    return 0;
}
