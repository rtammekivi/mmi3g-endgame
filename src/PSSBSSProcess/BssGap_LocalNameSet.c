/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BdmNameMsg {
    int type;
    void (*cb)(void);
    void *ctx;
    unsigned int len;
    char *name;
    int pad[4];
};

struct BssGapCall {
    struct Gcf *call;
    void *timer;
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
    char pad44[0x9c - 0x44];
    struct BssMsg localNameMsg;
    struct BssGapCall localName;
    char localNameBuf[249];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_el_msg[] __asm__("s_08360424");
extern const char s_el_ud[] __asm__("s_08360450");
extern const char s_el_bdm[] __asm__("s_08360478");
extern const char s_el_write[] __asm__("s_083604a0");
extern const char s_cl_inval_comp[] __asm__("s_083604c8");
extern const char s_cl_inval_call[] __asm__("s_083604f8");
extern const char s_cl_busy[] __asm__("s_0836052c");
extern const char s_cl_reset[] __asm__("s_0836055c");
extern const char s_cl_create[] __asm__("s_083605a4");
extern const char s_cl_hci[] __asm__("s_083605d4");
extern const char s_name[] __asm__("s_08360610");
extern const char s_cl_getstr[] __asm__("s_08360618");
extern const char s_cl_toolong[] __asm__("s_0836064c");
extern const char s_cl_send[] __asm__("s_08360674");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int BSS_CreateResp(void *req, struct Gcf **resp, void (*cb)(void *ud), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespLocalNameSet(const char *error) __asm__("FUN_081aa6c4");
void BssGap_TimeoutLocalNameSet(void *ud) __asm__("FUN_081abff0");

void BssGap_ExecLocalNameSet(struct BssMsg *m) __asm__("FUN_081ac02c");
int BssGap_CallLocalNameSetCB(struct BssGap *g, void *req) __asm__("FUN_081ac0d4");

void BssGap_ExecLocalNameSet(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmNameMsg b;
    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_ud);
        return;
    }
    if (g->bdm == 0)
        CDispatcher_SendError2Router(g->owner, s_el_bdm);
    else {
        b.type = 4;
        b.cb = BssGap_BdmCallback;
        b.ctx = g;
        b.name = bssgap.localNameBuf;
        b.len = StarRec_PAL_strlen(bssgap.localNameBuf);
        if (io_write(g->bdm, &b, 0) == 0)
            return;
        CDispatcher_SendError2Router(g->owner, s_el_write);
    }
    BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
}

int BssGap_CallLocalNameSetCB(struct BssGap *g, void *req)
{
    const char *name = 0;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cl_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_inval_call);
    else if (g->localName.call != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cl_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cl_reset);
        BssGap_BusyCommon(req);
    } else if (!BSS_CreateResp(req, &g->localName.call, BssGap_TimeoutLocalNameSet, g, 10, &g->localName.timer))
        CDispatcher_SendError2Router(g->owner, s_cl_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cl_hci);
        BssGap_RespLocalNameSet(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_name, &name) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cl_getstr);
        BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(name) > 248) {
        CDispatcher_SendError2Router(g->owner, s_cl_toolong);
        BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        StarRec_PAL_strcpy(g->localNameBuf, name);
        g->localNameMsg.fn = BssGap_ExecLocalNameSet;
        g->localNameMsg.arg = g;
        if (!BSS_SendMsg(&g->localNameMsg)) {
            CDispatcher_SendError2Router(g->owner, s_cl_send);
            BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
