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
    long type;
    void (*cb)(void);
    struct BssGap *ctx;
    long a;
    long b;
    long c;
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
extern const char s_GAP_ERROR_TIMEOUT[] __asm__("s_0835d98c");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_e3_msg[] __asm__("s_0836240c");
extern const char s_e3_ud[] __asm__("s_0836243c");
extern const char s_e3_sdap[] __asm__("s_08362464");
extern const char s_e3_rec[] __asm__("s_08362490");
extern const char s_e3_entry[] __asm__("s_083624c0");
extern const char s_e3_disc[] __asm__("s_083624f4");
extern const char s_e2_msg[] __asm__("s_0836252c");
extern const char s_e2_ud[] __asm__("s_0836255c");
extern const char s_e2_bdm[] __asm__("s_08362584");
extern const char s_e2_start[] __asm__("s_083625b0");
extern const char s_e2_write[] __asm__("s_083625c4");
extern const char s_rd_inval[] __asm__("s_083622d4");
extern const char s_rd_timer[] __asm__("s_083622fc");
extern const char s_num_devices[] __asm__("s_08362328");
extern const char s_rd_append[] __asm__("s_08362334");
extern const char s_rd_common[] __asm__("s_08362388");
extern const char s_td_ud[] __asm__("s_083623b4");
extern const char s_dd_send[] __asm__("s_083623e0");
extern const char s_e1_msg[] __asm__("s_083625f0");
extern const char s_e1_ud[] __asm__("s_08362620");
extern const char s_e1_bdm[] __asm__("s_08362648");
extern const char s_e1_start[] __asm__("s_08362674");
extern const char s_e1_write[] __asm__("s_08362684");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct BtDev *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
int BssGap_ExecServiceDiscovery(void *addr) __asm__("FUN_081a9a38");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssGap_RespCommon(void *call, const char *error) __asm__("FUN_081aa30c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");

int BssGap_RespDeviceSearch(const char *error, int num) __asm__("FUN_081ad3b0");
void BssGap_ExecDeviceSearchS3(struct BssMsg *m) __asm__("FUN_081ad530");
void BssGap_TimeoutDeviceSearch(void *ud) __asm__("FUN_081ad47c");
void BssGap_DoneDeviceSearchS3(void) __asm__("FUN_081ad4c0");
void BssGap_ExecDeviceSearchS2(struct BssMsg *m) __asm__("FUN_081ad64c");
void BssGap_ExecDeviceSearchS1(struct BssMsg *m) __asm__("FUN_081ad6f8");

int BssGap_RespDeviceSearch(const char *error, int num)
{
    int ok = 0;
    int r;

    if (bssgap.srchCall == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rd_inval);
    else if (StarRec_PAL_strcmp(error, s_GAP_ERROR_TIMEOUT) != 0 && BSS_StopTimer(bssgap.srchTimer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rd_timer);
    else if ((r = GCFStruct_AppendIntFV(bssgap.srchCall, s_num_devices, num)) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rd_append);
    else if (BssGap_RespCommon(&bssgap.srchCall, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rd_common);
    else {
        bssgap.srchMode = 0;
        bssgap.srchActive = 0;
        ok = 1;
    }
    return ok;
}

void BssGap_TimeoutDeviceSearch(void *ud)
{
    struct BssGap *g = ud;

    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_td_ud);
    else
        BssGap_RespDeviceSearch(s_GAP_ERROR_TIMEOUT, g->numDevices);
}

void BssGap_DoneDeviceSearchS3(void)
{
    bssgap.srchStep++;
    bssgap.srchMsg.fn = BssGap_ExecDeviceSearchS3;
    bssgap.srchMsg.arg = &bssgap;
    if (BSS_SendMsg(&bssgap.srchMsg) == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_dd_send);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    }
}

void BssGap_ExecDeviceSearchS3(struct BssMsg *m)
{
    struct BssGap *g;
    struct BtDev *dev;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_e3_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_e3_ud);
        return;
    }
    dev = 0;
    if (g->sdap == 0) {
        CDispatcher_SendError2Router(g->owner, s_e3_sdap);
    } else {
        for (; bssgap.srchStep < bt_devGetCount(); bssgap.srchStep++) {
            dev = bt_devGet(bssgap.srchStep);
            if (dev == 0)
                CDispatcher_SendInfo2Router(bssgap.owner, s_e3_rec);
            else if (dev->state - 1 <= 1)
                break;
        }
        if (bssgap.srchStep >= bt_devGetCount()) {
            BssGap_RespDeviceSearch(s_GAP_ERROR_NONE, bssgap.numDevices);
            return;
        }
        if (dev == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_e3_entry);
        } else {
            if (BssGap_ExecServiceDiscovery(dev) != 0)
                return;
            CDispatcher_SendInfo2Router(bssgap.owner, s_e3_disc);
        }
    }
    BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
}

void BssGap_ExecDeviceSearchS2(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmSearchMsg msg;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_e2_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_e2_ud);
        return;
    }
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_e2_bdm);
    } else {
        CDispatcher_SendInfo2Router(g->owner, s_e2_start);
        msg.type = 2;
        msg.cb = BssGap_BdmCallback;
        msg.ctx = g;
        msg.b = 0;
        msg.a = 0;
        if (io_write(g->bdm, &msg, 0) == 0)
            return;
        CDispatcher_SendError2Router(g->owner, s_e2_write);
    }
    BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
}

void BssGap_ExecDeviceSearchS1(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmSearchMsg msg;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_e1_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_e1_ud);
        return;
    }
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_e1_bdm);
    } else {
        CDispatcher_SendInfo2Router(g->owner, s_e1_start);
        msg.type = 0;
        msg.cb = BssGap_BdmCallback;
        msg.c = 0;
        msg.ctx = g;
        msg.a = g->inqA;
        msg.b = g->inqB;
        if (io_write(g->bdm, &msg, 0) == 0)
            return;
        CDispatcher_SendError2Router(g->owner, s_e1_write);
    }
    BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
}
