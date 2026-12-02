/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGapDev {
    int f00;
    int f04;
    struct BssGapCall conn;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    void *bdm;
    char pad18[0x1c - 0x18];
    int state;
    char pad20[0x3c - 0x20];
    void *codecMgr;
    int fatalPending;
    void *fatalTimer;
    struct BssGapCall diag;
    char pad50[0x64 - 0x50];
    void *openCall;
    char pad68[0x94 - 0x68];
    void *localAddrCall;
    char pad98[0xa4 - 0x98];
    void *localNameCall;
    char pada8[0x1b4 - 0xa8];
    void *accessCall;
    char pad1b8[0x1c8 - 0x1b8];
    void *secModeCall;
    char pad1cc[0x1e0 - 0x1cc];
    void *passkeyList;
    char pad1e4[0x20c - 0x1e4];
    struct BssGapDev devConn;
    struct BssGapDev devDisc;
    struct BssMsg srchMsg;
    struct BssMsg abrtMsg;
    void *srchCall;
    void *srchTimer;
    int srchMode;
    int srchActive;
    int inqA;
    int inqB;
    int numDevices;
    char pad258[0x2ac - 0x258];
    void *removeCall;
    char pad2b0[0x2b4 - 0x2b0];
    char removeAddr[0x550 - 0x2b4];
    char reqAddr[18];
    char reqService[18];
    char pad574[0x5c0 - 0x574];
    void *radioCall;
    char pad5c4[0x5f4 - 0x5c4];
    void *hciCall;
};

struct BdmEvent {
    unsigned int type;
    union {
        struct {
            void *p1;
            void *p2;
            int f0c;
            int f10;
            void *p5;
        } d;
    } u;
};

struct BdmMsg {
    int type;
    void *addr;
    int a;
    int b;
    int pad[5];
};

struct BtDev {
    char addr[0x130];
    int services;
    int versions;
    int f138;
    int f13c;
};

struct BtService {
    unsigned short id;
    unsigned short f02;
};

struct PasskeyReq {
    void *timer;
    char address[20];
    void *device;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_empty2[] __asm__("s_0835fa78");
extern const char s_CODEC_HEX[] __asm__("s_0835b178");
extern const char s_PASSKEY_REQUIRED[] __asm__("s_0835ca60");
extern const char s_PAIRING_COMPLETE[] __asm__("s_0835ca7c");
extern const char s_PAIRING_ERROR[] __asm__("s_0835ca98");
extern const char s_SERVICE_REQUEST[] __asm__("s_0835cab0");
extern const char s_SERVICE_REQUEST_COMPLETE[] __asm__("s_0835cac8");
extern const char s_DEVICE_DISCONNECTED[] __asm__("s_0835cb64");
extern const char s_DIAG_ERROR_SYSTEM[] __asm__("s_0835d454");
extern const char s_DIAG_OK[] __asm__("s_0835d584");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_reason[] __asm__("s_0835eb04");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_name[] __asm__("s_08360610");
extern const char s_REASON_OTHER[] __asm__("s_08365938");
extern const char s_service[] __asm__("s_08366818");
extern const char s_REASON_TIMEOUT[] __asm__("s_0836a774");
extern const char s_ev_handle[] __asm__("s_0836aae8");
extern const char s_ev_ud[] __asm__("s_0836ab0c");
extern const char s_do_dlc[] __asm__("s_0836ab2c");
extern const char s_do_rec[] __asm__("s_0836ab58");
extern const char s_do_slc[] __asm__("s_0836ab80");
extern const char s_ev_init_err[] __asm__("s_0836abb0");
extern const char s_ev_addr_err[] __asm__("s_0836abe0");
extern const char s_ev_name_err[] __asm__("s_0836ac18");
extern const char s_ev_acc_err[] __asm__("s_0836ac4c");
extern const char s_ev_acc_busy[] __asm__("s_0836ac88");
extern const char s_s1_mode[] __asm__("s_0836acc4");
extern const char s_s1_send[] __asm__("s_0836ace8");
extern const char s_ev_inq_err[] __asm__("s_0836ad14");
extern const char s_s2_mode[] __asm__("s_0836ad44");
extern const char s_s2_send[] __asm__("s_0836ad68");
extern const char s_ev_rnr_err[] __asm__("s_0836ad94");
extern const char s_ev_arm_err[] __asm__("s_0836add0");
extern const char s_dr_bdm[] __asm__("s_0836ae0c");
extern const char s_dr_del[] __asm__("s_0836ae48");
extern const char s_ev_sm3_err[] __asm__("s_0836ae78");
extern const char s_pr_addr[] __asm__("s_0836aeac");
extern const char s_pr_name[] __asm__("s_0836aef0");
extern const char s_pr_dev[] __asm__("s_0836af34");
extern const char s_pr_multi[] __asm__("s_0836af78");
extern const char s_pr_mem[] __asm__("s_0836afb4");
extern const char s_pr_timer[] __asm__("s_0836afd8");
extern const char s_pr_insert[] __asm__("s_0836b008");
extern const char s_pr_create[] __asm__("s_0836b03c");
extern const char s_pr_append_addr[] __asm__("s_0836b074");
extern const char s_pr_append_name[] __asm__("s_0836b0cc");
extern const char s_pr_send[] __asm__("s_0836b120");
extern const char s_pc_addr[] __asm__("s_0836b164");
extern const char s_pc_match[] __asm__("s_0836b1a8");
extern const char s_pc_timer[] __asm__("s_0836b208");
extern const char s_pc_create[] __asm__("s_0836b238");
extern const char s_pc_append_addr[] __asm__("s_0836b270");
extern const char s_pc_send[] __asm__("s_0836b2c8");
extern const char s_ev_pair_err[] __asm__("s_0836b30c");
extern const char s_pe_addr[] __asm__("s_0836b33c");
extern const char s_pe_match[] __asm__("s_0836b380");
extern const char s_pe_timer[] __asm__("s_0836b3dc");
extern const char s_pe_create[] __asm__("s_0836b408");
extern const char s_pe_append_addr[] __asm__("s_0836b43c");
extern const char s_REASON_USER[] __asm__("s_0836b490");
extern const char s_REASON_UNKNOWN[] __asm__("s_0836b49c");
extern const char s_pe_append_reason[] __asm__("s_0836b4ac");
extern const char s_pe_send[] __asm__("s_0836b500");
extern const char s_sr_addr[] __asm__("s_0836b540");
extern const char s_sr_service[] __asm__("s_0836b584");
extern const char s_sr_multi[] __asm__("s_0836b5c8");
extern const char s_sr_create[] __asm__("s_0836b5fc");
extern const char s_sr_append_name[] __asm__("s_0836b634");
extern const char s_sr_append_addr[] __asm__("s_0836b688");
extern const char s_sr_append_service[] __asm__("s_0836b6e0");
extern const char s_sr_send[] __asm__("s_0836b738");
extern const char s_sr_slc[] __asm__("s_0836b77c");
extern const char s_sc_addr[] __asm__("s_0836b7b4");
extern const char s_sc_service[] __asm__("s_0836b800");
extern const char s_sc_match[] __asm__("s_0836b84c");
extern const char s_sc_create[] __asm__("s_0836b8b4");
extern const char s_sc_append_addr[] __asm__("s_0836b8f4");
extern const char s_sc_append_service[] __asm__("s_0836b954");
extern const char s_sc_send[] __asm__("s_0836b9b4");
extern const char s_ev_radio_err[] __asm__("s_0836ba00");
extern const char s_ev_diag_err[] __asm__("s_0836ba38");
extern const char s_REASON_REMOTE[] __asm__("s_0836ba64");
extern const char s_REASON_LINK_LOSS[] __asm__("s_0836ba90");
extern const char s_REASON_LOCAL[] __asm__("s_0836bab0");
extern const char s_REASON_ROLE[] __asm__("s_0836bad8");
extern const char s_dd_create[] __asm__("s_0836bb08");
extern const char s_dd_append_addr[] __asm__("s_0836bb44");
extern const char s_dd_append_reason[] __asm__("s_0836bba0");
extern const char s_dd_send[] __asm__("s_0836bbf8");
extern const char s_hc_len[] __asm__("s_0836bc40");
extern const char s_hc_encode[] __asm__("s_0836bc78");

int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_LL_addFirst(void *list, void *item) __asm__("FUN_080475f0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_LL_search(void *list, void *item, const void *key, void *cmp) __asm__("FUN_08047fe4");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out,
                              unsigned int *outLen) __asm__("FUN_08049244");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_StartTimer(void (*cb)(void *ctx), void *ctx, int sec, void **h) __asm__("FUN_081a8e84");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_CompareName(void *a, const char *b) __asm__("FUN_081a9958");
int BssGap_LookupCod(const char *name, unsigned short *major, unsigned short *minor) __asm__("FUN_081a998c");
int BssGap_DoneDiagExecute(struct BssGapCall *c, const char *result, unsigned int status) __asm__("FUN_081a9f84");
int BssGap_RespOpen(const char *error) __asm__("FUN_081aa58c");
int BssGap_RespLocalNameSet(const char *error) __asm__("FUN_081aa6c4");
int BssGap_RespAccessibilitySet(const char *error) __asm__("FUN_081aa7c4");
int BssGap_RespSecurityModeSet(const char *error) __asm__("FUN_081aa860");
int BssGap_RespDeviceRemove(const char *error) __asm__("FUN_081aac3c");
int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214");
int BssGap_RespDeviceSearch(const char *error, int num) __asm__("FUN_081ad3b0");
void BssGap_ExecDeviceSearchS3(struct BssMsg *m) __asm__("FUN_081ad530");
void BssGap_ExecDeviceSearchS2(struct BssMsg *m) __asm__("FUN_081ad64c");
int BssGap_RespRadioStatusGet(const char *error, int num, void *e) __asm__("FUN_081adc48");
int BssGap_DoneDeviceConnect(struct BssGapDev *d, const char *error) __asm__("FUN_081ae960");
int BssGap_DoneDeviceDisconnect(struct BssGapDev *d, const char *error) __asm__("FUN_081aebfc");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");
int BssGap_EvntDeviceListChanged(void) __asm__("FUN_081b2160");
int BssGap_EvntServiceListChanged(const char *address, int a, int b, int c, int d) __asm__("FUN_081b2354");
int BssGap_EvntHciFatalError(void) __asm__("FUN_081b391c");
void BssGap_HciFatalError(void *ctx) __asm__("FUN_081b39c4");
void BssGap_TimeoutPasskeyRequired(void *req) __asm__("FUN_081b39e4");
int BssGap_EvntServiceRequestError(const char *addr, const char *service) __asm__("FUN_081b3b04");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct BtDev *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");
int bt_devAddService(const char *addr, const struct BtService *svc) __asm__("FUN_081e0cd8");
int bt_devAddService2(const char *addr, const unsigned short *svc) __asm__("FUN_081e0e50");
int bt_devRemove(const char *addr) __asm__("FUN_081e16a8");

void BssGap_BDMEventCB(struct BdmEvent *ev, void *ud) __asm__("FUN_081b3cb4");

static inline void DoneOpen(void)
{
    int n;
    int i;
    struct BtDev *dev;

    n = bt_devGetCount();
    if (n > 0) {
        if (BssGap_EvntDeviceListChanged() == 0)
            CDispatcher_SendInfo2Router(bssgap.owner, s_do_dlc);
        for (i = 0; i < n; i++) {
            dev = bt_devGet(i);
            if (dev == 0)
                CDispatcher_SendError2Router(bssgap.owner, s_do_rec);
            else if (dev->services != 0
                     && BssGap_EvntServiceListChanged(dev->addr, dev->services, dev->versions, dev->f138,
                                                      dev->f13c) == 0)
                CDispatcher_SendInfo2Router(bssgap.owner, s_do_slc);
        }
    }
}

static inline void DoneDeviceSearchS1(int num)
{
    bssgap.numDevices = num;
    if (bssgap.srchMode == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_s1_mode);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else if (bssgap.srchMode == 1)
        BssGap_RespDeviceSearch(s_GAP_ERROR_NONE, 0);
    else if (bssgap.srchMode == 2)
        BssGap_RespDeviceSearch(s_GAP_ERROR_NONE, bssgap.numDevices);
    else {
        bssgap.srchActive = 2;
        bssgap.srchMsg.fn = BssGap_ExecDeviceSearchS2;
        bssgap.srchMsg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.srchMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_s1_send);
            BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
        }
    }
}

static inline void DoneDeviceSearchS2(void)
{
    if (bssgap.srchCall == 0)
        return;
    if (bssgap.srchMode == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_s2_mode);
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    } else switch (bssgap.srchMode) {
    case 1:
    case 3:
        BssGap_RespDeviceSearch(s_GAP_ERROR_NONE, bssgap.numDevices);
        break;
    default:
        bssgap.srchActive = 3;
        bssgap.srchMsg.fn = BssGap_ExecDeviceSearchS3;
        bssgap.srchMsg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.srchMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_s2_send);
            BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
        }
        break;
    }
}

static inline void DoneDeviceRemove(void)
{
    struct BdmMsg msg;

    if (bssgap.removeCall == 0)
        return;
    msg.type = 18;
    msg.addr = bssgap.removeAddr;
    msg.a = 19;
    msg.b = 1;
    if (bssgap.bdm == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dr_bdm);
    else
        io_write(bssgap.bdm, &msg, 0);
    if (bt_devRemove(bssgap.removeAddr) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_dr_del);
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
    }
    BssGap_RespDeviceRemove(s_GAP_ERROR_NONE);
}

static inline void EvntPasskeyRequired(const char *addr, const char *name, void *dev)
{
    struct PasskeyReq *req = 0;
    int sent = 0;
    int timer = 0;
    void *iter;
    void *evnt;
    const char *dest;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_addr);
    else if (name == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_name);
    else if (dev == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_dev);
    else if (StarRec_LL_search(bssgap.passkeyList, &req, addr, BssGap_CompareName) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_multi);
    else if ((req = internStarRec_PAL_calloc(1, sizeof(struct PasskeyReq))) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_mem);
    else if (BSS_StartTimer(BssGap_TimeoutPasskeyRequired, req, 60, &req->timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pr_timer);
    else {
        timer = 1;
        if (StarRec_LL_addFirst(bssgap.passkeyList, req) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_pr_insert);
        else {
            iter = 0;
            StarRec_PAL_strcpy(req->address, addr);
            req->device = dev;
            while ((dest = BssGap_NextEvntDest(&iter, s_PASSKEY_REQUIRED)) != 0) {
                evnt = 0;
                if (GCFStruct_CreateEvnt(dest, s_PASSKEY_REQUIRED, &evnt) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_pr_create);
                else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_pr_append_addr);
                else if (GCFStruct_AppendStringFV(evnt, s_name, name) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_pr_append_name);
                else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                    GCFStruct_FreeGCFStruct(evnt);
                    CDispatcher_SendError2Router(bssgap.owner, s_pr_send);
                } else
                    sent++;
            }
        }
    }
    if (sent == 0) {
        if (timer == 1)
            BSS_StopTimer(req->timer);
        if (req != 0) {
            StarRec_LL_remove(bssgap.passkeyList, req);
            internStarRec_PAL_free(req);
        }
    }
}

static inline void EvntPairingComplete(const char *addr)
{
    int ok = 0;
    int sent;
    struct PasskeyReq *req = 0;
    void *iter;
    void *evnt;
    const char *dest;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pc_addr);
    else if (StarRec_LL_search(bssgap.passkeyList, &req, addr, BssGap_CompareName) != 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_pc_match);
    else if (req == 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_pc_match);
    else if (BSS_StopTimer(req->timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pc_timer);
    else {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_PAIRING_COMPLETE)) != 0) {
            evnt = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_PAIRING_COMPLETE, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_pc_create);
            else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_pc_append_addr);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_pc_send);
            } else
                sent = 1;
            ok = ok && sent;
        }
    }
    if (req != 0) {
        StarRec_LL_remove(bssgap.passkeyList, req);
        internStarRec_PAL_free(req);
    }
}

static inline void EvntPairingError(const char *addr, int reason)
{
    int ok = 0;
    int sent;
    struct PasskeyReq *req = 0;
    void *iter;
    void *evnt;
    const char *dest;
    const char *r;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pe_addr);
    else if (StarRec_LL_search(bssgap.passkeyList, &req, addr, BssGap_CompareName) != 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_pe_match);
    else if (req == 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_pe_match);
    else if (BSS_StopTimer(req->timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pe_timer);
    else {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_PAIRING_ERROR)) != 0) {
            evnt = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_PAIRING_ERROR, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_pe_create);
            else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_pe_append_addr);
            else {
                if (reason == 1)
                    r = s_REASON_USER;
                else if (reason == 2)
                    r = s_REASON_TIMEOUT;
                else
                    r = s_REASON_UNKNOWN;
                if (GCFStruct_AppendIdentFV(evnt, s_reason, r) != 0)
                    CDispatcher_SendError2Router(bssgap.owner, s_pe_append_reason);
                else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                    GCFStruct_FreeGCFStruct(evnt);
                    CDispatcher_SendError2Router(bssgap.owner, s_pe_send);
                } else
                    sent = 1;
            }
            ok = ok && sent;
        }
    }
    if (req != 0) {
        StarRec_LL_remove(bssgap.passkeyList, req);
        internStarRec_PAL_free(req);
    }
}

static inline void EvntServiceRequest(const char *addr, const char *service)
{
    int sent = 0;
    struct BtDev *dev = 0;
    struct BtService svc1 = {0};
    unsigned short svc2 = 0;
    int added = 0;
    void *iter;
    void *evnt;
    const char *dest;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sr_addr);
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sr_service);
    else if (StarRec_PAL_strlen(bssgap.reqAddr) != 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_sr_multi);
    else {
        iter = 0;
        while ((dest = BssGap_NextEvntDest(&iter, s_SERVICE_REQUEST)) != 0) {
            evnt = 0;
            if (GCFStruct_CreateEvnt(dest, s_SERVICE_REQUEST, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sr_create);
            else if (GCFStruct_AppendStringFV(evnt, s_name, s_empty) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sr_append_name);
            else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sr_append_addr);
            else if (GCFStruct_AppendStringFV(evnt, s_service, service) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sr_append_service);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_sr_send);
            } else
                sent++;
        }
    }
    if (sent > 0) {
        StarRec_PAL_strcpy(bssgap.reqAddr, addr);
        StarRec_PAL_strcpy(bssgap.reqService, service);
        dev = bt_devGet(bt_devIndex(addr));
        if (dev != 0 && BssGap_LookupCod(bssgap.reqService, &svc2, &svc1.id) == 1) {
            if (bt_devAddService(addr, &svc1) == 0)
                added = 1;
            if (bt_devAddService2(addr, &svc2) == 0)
                added = 1;
            if (added == 1
                && BssGap_EvntServiceListChanged(addr, dev->services, dev->versions, dev->f138, dev->f13c) != 1)
                CDispatcher_SendError2Router(bssgap.owner, s_sr_slc);
        }
    }
}

static inline void EvntServiceRequestComplete(const char *addr, const char *service)
{
    int ok = 0;
    int sent;
    void *iter;
    void *evnt;
    const char *dest;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sc_addr);
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sc_service);
    else if (StarRec_PAL_strcmp(bssgap.reqAddr, addr) != 0 || StarRec_PAL_strcmp(bssgap.reqService, service) != 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_sc_match);
    else {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_SERVICE_REQUEST_COMPLETE)) != 0) {
            evnt = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_SERVICE_REQUEST_COMPLETE, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sc_create);
            else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sc_append_addr);
            else if (GCFStruct_AppendStringFV(evnt, s_service, service) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_sc_append_service);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_sc_send);
            }
            else
                sent = 1;
            ok = ok && sent;
        }
        bssgap.reqAddr[0] = 0;
        bssgap.reqService[0] = 0;
    }
}

static inline void EvntDeviceDisconnected(const char *addr, const char *reason)
{
    void *iter;
    void *evnt;
    const char *dest;

    iter = 0;
    while ((dest = BssGap_NextEvntDest(&iter, s_DEVICE_DISCONNECTED)) != 0) {
        evnt = 0;
        if (GCFStruct_CreateEvnt(dest, s_DEVICE_DISCONNECTED, &evnt) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_dd_create);
        else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_dd_append_addr);
        else if (GCFStruct_AppendIdentFV(evnt, s_reason, reason) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_dd_append_reason);
        else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
            GCFStruct_FreeGCFStruct(evnt);
            CDispatcher_SendError2Router(bssgap.owner, s_dd_send);
        }
    }
}

static inline void DoneSendHCICommand(const void *data, int n)
{
    char buf[41];
    unsigned int len;

    buf[0] = s_empty2[0];
    memset(buf + 1, 0, 40);
    len = 0;
    if (StarRec_StrCodecMgrEncode(bssgap.codecMgr, s_CODEC_HEX, data, n, 0, &len) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_hc_encode);
    else if (len > 40)
        CDispatcher_SendError2Router(bssgap.owner, s_hc_len);
    else if (StarRec_StrCodecMgrEncode(bssgap.codecMgr, s_CODEC_HEX, data, n, buf, &len) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_hc_encode);
    else {
        BssGap_RespSendHCICommand(s_GAP_ERROR_NONE, buf);
        return;
    }
    BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
}

void BssGap_BDMEventCB(struct BdmEvent *ev, void *ud)
{
    const char *r;

    if (ev == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_handle);
    else if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_ud);
    else switch (ev->type) {
    case 1:
        if (bssgap.fatalPending != 0) {
            BSS_StopTimer(bssgap.fatalTimer);
            BssGap_EvntHciFatalError();
            bssgap.fatalPending = 0;
        } else if (bssgap.openCall != 0) {
            BssGap_RespOpen(s_GAP_ERROR_NONE);
            bssgap.state = 0;
            DoneOpen();
        }
        break;
    case 2:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_init_err);
        if (bssgap.openCall != 0)
            BssGap_RespOpen(s_GAP_ERROR_DEFAULT);
        break;
    case 31:
        if (bssgap.localAddrCall != 0)
            BssGap_RespLocalAddressGet(s_GAP_ERROR_NONE, ev->u.d.p1);
        break;
    case 32:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_addr_err);
        if (bssgap.localAddrCall != 0)
            BssGap_RespLocalAddressGet(s_GAP_ERROR_DEFAULT, 0);
        break;
    case 26:
        if (bssgap.localNameCall != 0)
            BssGap_RespLocalNameSet(s_GAP_ERROR_NONE);
        break;
    case 27:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_name_err);
        if (bssgap.localNameCall != 0)
            BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
        break;
    case 28:
        if (bssgap.accessCall != 0)
            BssGap_RespAccessibilitySet(s_GAP_ERROR_NONE);
        break;
    case 29:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_acc_err);
        if (bssgap.accessCall != 0)
            BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
        break;
    case 30:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_acc_busy);
        if (bssgap.accessCall != 0)
            BssGap_RespAccessibilitySet(s_GAP_ERROR_BUSY);
        break;
    case 3:
        if (bssgap.srchCall != 0)
            DoneDeviceSearchS1((int)ev->u.d.p1);
        break;
    case 5:
        if (bssgap.srchCall != 0)
            BssGap_RespDeviceSearch(s_GAP_ERROR_NONE, 0);
        break;
    case 4:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_inq_err);
        if (bssgap.srchCall != 0)
            BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
        break;
    case 6:
        DoneDeviceSearchS2();
        break;
    case 7:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_rnr_err);
        if (bssgap.srchCall != 0)
            BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
        break;
    case 10:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_arm_err);
    case 9:
        DoneDeviceRemove();
        break;
    case 15:
        if (bssgap.secModeCall != 0)
            BssGap_RespSecurityModeSet(s_GAP_ERROR_NONE);
        break;
    case 16:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_sm3_err);
        if (bssgap.secModeCall != 0)
            BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
        break;
    case 8:
        EvntPasskeyRequired(ev->u.d.p1, ev->u.d.p2 != 0 ? ev->u.d.p2 : s_empty, ev->u.d.p5);
        break;
    case 13:
        EvntPairingComplete(ev->u.d.p1);
        break;
    case 14:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_pair_err);
        EvntPairingError(ev->u.d.p1, (int)ev->u.d.p2);
        break;
    case 34:
        EvntServiceRequest(ev->u.d.p1, ev->u.d.p2);
        break;
    case 35:
        if (ev->u.d.p1 != 0 && ev->u.d.p2 != 0 && StarRec_PAL_strcmp(ev->u.d.p1, bssgap.reqAddr) == 0
            && StarRec_PAL_strcmp(ev->u.d.p2, bssgap.reqService) == 0)
            EvntServiceRequestComplete(ev->u.d.p1, ev->u.d.p2);
        break;
    case 36:
        if (ev->u.d.p1 != 0 && ev->u.d.p2 != 0 && StarRec_PAL_strcmp(ev->u.d.p1, bssgap.reqAddr) == 0
            && StarRec_PAL_strcmp(ev->u.d.p2, bssgap.reqService) == 0)
            BssGap_EvntServiceRequestError(ev->u.d.p1, ev->u.d.p2);
        break;
    case 17:
        if (bssgap.radioCall != 0)
            BssGap_RespRadioStatusGet(s_GAP_ERROR_NONE, (int)ev->u.d.p1, ev->u.d.p2);
        break;
    case 18:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_radio_err);
        if (bssgap.radioCall != 0)
            BssGap_RespRadioStatusGet(s_GAP_ERROR_DEFAULT, 0, 0);
        break;
    case 37:
        if (bssgap.diag.call != 0)
            BssGap_DoneDiagExecute(&bssgap.diag, s_DIAG_OK, (unsigned int)ev->u.d.p1);
        break;
    case 38:
        CDispatcher_SendInfo2Router(bssgap.owner, s_ev_diag_err);
        if (bssgap.diag.call != 0)
            BssGap_DoneDiagExecute(&bssgap.diag, s_DIAG_ERROR_SYSTEM, 0);
        break;
    case 24:
        if (bssgap.devConn.conn.call != 0)
            BssGap_DoneDeviceConnect(&bssgap.devConn, s_GAP_ERROR_NONE);
        break;
    case 25:
        switch ((unsigned int)ev->u.d.p1) {
        case 19:
            r = s_REASON_REMOTE;
            break;
        case 8:
            r = s_REASON_LINK_LOSS;
            break;
        case 22:
            r = s_REASON_LOCAL;
            break;
        case 33:
            r = s_REASON_ROLE;
            break;
        default:
            r = s_REASON_OTHER;
            break;
        }
        if ((unsigned int)ev->u.d.p1 == 33 || (unsigned int)ev->u.d.p1 == 8)
            EvntDeviceDisconnected(ev->u.d.p2, r);
        if (bssgap.devConn.conn.call != 0)
            BssGap_DoneDeviceConnect(&bssgap.devConn, s_GAP_ERROR_DEFAULT);
        if (bssgap.devDisc.conn.call != 0)
            BssGap_DoneDeviceDisconnect(&bssgap.devDisc, s_GAP_ERROR_NONE);
        break;
    case 21:
        if (bssgap.hciCall != 0)
            DoneSendHCICommand(ev->u.d.p1, (int)ev->u.d.p2);
        break;
    case 22:
        if (bssgap.hciCall != 0)
            BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
        break;
    case 39:
        bssgap.fatalPending = 1;
        BSS_StartTimer(BssGap_HciFatalError, 0, 60, &bssgap.fatalTimer);
        break;
    }
}
