/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BtDev {
    char addr[20];
    int cod;
    char name[0x114 - 0x18];
    unsigned conn;
    int svcConnected;
    int pad11c;
    unsigned security;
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
    char pad24[0x25c - 0x24];
    struct BssMsg devListMsg;
    void *devListCall;
    void *devListTimer;
    void *names;
    void *addrs;
    void *cods;
    void *secs;
    void *conns;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_sd_rec[] __asm__("s_083633e0");
extern const char s_SEC_UNKNOWN[] __asm__("s_08363418");
extern const char s_SEC_UNTRUSTED[] __asm__("s_08363434");
extern const char s_SEC_TRUSTED[] __asm__("s_08363450");
extern const char s_sd_state[] __asm__("s_0836346c");
extern const char s_CONN_NOT_IN_RANGE[] __asm__("s_083634a4");
extern const char s_CONN_IN_RANGE[] __asm__("s_083634c4");
extern const char s_CONN_SVC[] __asm__("s_083634e0");
extern const char s_CONN_CONNECTED[] __asm__("s_08363508");
extern const char s_sd_name[] __asm__("s_08363528");
extern const char s_sd_addr[] __asm__("s_08363578");
extern const char s_sd_cod[] __asm__("s_083635cc");
extern const char s_sd_sec[] __asm__("s_08363628");
extern const char s_sd_conn[] __asm__("s_0836367c");
extern const char s_el_msg[] __asm__("s_083636d4");
extern const char s_el_ud[] __asm__("s_08363704");
extern const char s_el_names[] __asm__("s_0836372c");
extern const char s_el_addrs[] __asm__("s_08363760");
extern const char s_el_cods[] __asm__("s_08363798");
extern const char s_el_secs[] __asm__("s_083637d8");
extern const char s_el_conns[] __asm__("s_08363810");

extern const char s_name_list[] __asm__("s_0835d6e0");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_address_list[] __asm__("s_08362e20");
extern const char s_cod_list[] __asm__("s_083639b0");
extern const char s_security_list[] __asm__("s_08363a18");
extern const char s_connection_list[] __asm__("s_08363a70");
extern const char s_cl_inval_comp[] __asm__("s_0836384c");
extern const char s_cl_inval_call[] __asm__("s_08363880");
extern const char s_cl_busy[] __asm__("s_083638b4");
extern const char s_bl_create[] __asm__("s_083638e8");
extern const char s_bl_init_names[] __asm__("s_08363924");
extern const char s_bl_init_addrs[] __asm__("s_08363968");
extern const char s_bl_init_cods[] __asm__("s_083639c8");
extern const char s_bl_init_secs[] __asm__("s_08363a28");
extern const char s_bl_init_conns[] __asm__("s_08363a80");
extern const char s_bl_fv_names[] __asm__("s_08363ac8");
extern const char s_bl_fv_addrs[] __asm__("s_08363b08");
extern const char s_bl_fv_cods[] __asm__("s_08363b4c");
extern const char s_bl_fv_secs[] __asm__("s_08363b98");
extern const char s_bl_fv_conns[] __asm__("s_08363bdc");
extern const char s_bl_common[] __asm__("s_08363c24");
extern const char s_cl_names[] __asm__("s_08363c50");
extern const char s_cl_addrs[] __asm__("s_08363c80");
extern const char s_cl_cods[] __asm__("s_08363cb4");
extern const char s_cl_secs[] __asm__("s_08363cf0");
extern const char s_cl_conns[] __asm__("s_08363d24");
extern const char s_cl_init_names[] __asm__("s_08363d5c");
extern const char s_cl_init_addrs[] __asm__("s_08363da0");
extern const char s_cl_init_cods[] __asm__("s_08363de8");
extern const char s_cl_init_secs[] __asm__("s_08363e38");
extern const char s_cl_init_conns[] __asm__("s_08363e80");
extern const char s_cl_create[] __asm__("s_08363ecc");
extern const char s_cl_hci[] __asm__("s_08363efc");
extern const char s_cl_send[] __asm__("s_08363f38");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int BssGap_RespCommon(void **call, const char *error) __asm__("FUN_081aa30c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ctx), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_TimeoutDeviceListGet(void *ud) __asm__("FUN_081adc0c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct BtDev *bt_devGet(unsigned i) __asm__("FUN_081e08c8");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int BssGap_RespDeviceListGet(const char *error) __asm__("FUN_081aaa14");

int BssGap_SetDeviceListParameters(void *names, void *addrs, void *cods, void *secs, void *conns) __asm__("FUN_081adec8");
void BssGap_ExecDeviceListGet(struct BssMsg *m) __asm__("FUN_081ae068");
int BssGap_CallDeviceListGetCB(struct BssGap *g, void *req) __asm__("FUN_081ae124");

int BssGap_SetDeviceListParameters(void *names, void *addrs, void *cods, void *secs, void *conns)
{
    int ok = 1;
    unsigned i;
    unsigned n;
    struct BtDev *dev;
    char *name;
    char *addr;
    int cod;
    const char *sec;
    const char *conn;

    n = bt_devGetCount();
    for (i = 0; i < n; i++) {
        dev = bt_devGet(i);
        if (dev == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_rec);
            ok = 0;
            continue;
        }
        name = dev->name;
        addr = dev->addr;
        cod = dev->cod;
        sec = 0;
        conn = 0;
        switch (dev->security) {
        case 0:
            sec = s_SEC_UNKNOWN;
            break;
        case 1:
            sec = s_SEC_UNTRUSTED;
            break;
        case 2:
            sec = s_SEC_TRUSTED;
            break;
        default:
            ok = 0;
            CDispatcher_SendError2Router(bssgap.owner, s_sd_state);
            break;
        }
        switch (dev->conn) {
        case 0:
            conn = s_CONN_NOT_IN_RANGE;
            break;
        case 1:
            conn = s_CONN_IN_RANGE;
            break;
        case 2:
            if (dev->svcConnected != 0)
                conn = s_CONN_SVC;
            else
                conn = s_CONN_CONNECTED;
            break;
        default:
            ok = 0;
            CDispatcher_SendError2Router(bssgap.owner, s_sd_state);
            break;
        }
        if (StringList_Append(names, name) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_name);
            ok = 0;
        } else if (StringList_Append(addrs, addr) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_addr);
            ok = 0;
        } else if (GCFStruct_AppendIntListFV(cods, cod) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_cod);
            ok = 0;
        } else if (GCFStruct_AppendIdentListFV(secs, sec) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_sec);
            ok = 0;
        } else if (GCFStruct_AppendIdentListFV(conns, conn) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_sd_conn);
            ok = 0;
        }
    }
    return ok;
}

void BssGap_ExecDeviceListGet(struct BssMsg *m)
{
    struct BssGap *g;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_el_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_el_ud);
    else if (g->names == 0)
        CDispatcher_SendError2Router(g->owner, s_el_names);
    else if (g->addrs == 0)
        CDispatcher_SendError2Router(g->owner, s_el_addrs);
    else if (g->cods == 0)
        CDispatcher_SendError2Router(g->owner, s_el_cods);
    else if (g->secs == 0)
        CDispatcher_SendError2Router(g->owner, s_el_secs);
    else if (g->conns == 0)
        CDispatcher_SendError2Router(g->owner, s_el_conns);
    else {
        BssGap_SetDeviceListParameters(g->names, g->addrs, g->cods, g->secs, g->conns);
        BssGap_RespDeviceListGet(s_GAP_ERROR_NONE);
    }
}

static inline void BssGap_BusyDeviceListGet(struct BssGap *g, void *req)
{
    void *resp = 0;
    void *names = 0;
    void *addrs = 0;
    void *cods = 0;
    void *secs = 0;
    void *conns = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_create);
    else if (GCFStruct_InitListFV(&names, s_name_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_init_names);
    else if (GCFStruct_InitListFV(&addrs, s_address_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_init_addrs);
    else if (GCFStruct_InitListFV(&cods, s_cod_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_init_cods);
    else if (GCFStruct_InitListFV(&secs, s_security_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_init_secs);
    else if (GCFStruct_InitListFV(&conns, s_connection_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_init_conns);
    else if (GCFStruct_AppendFV(resp, names) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_fv_names);
    else if (GCFStruct_AppendFV(resp, addrs) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_fv_addrs);
    else if (GCFStruct_AppendFV(resp, cods) != 0)
        CDispatcher_SendError2Router(g->owner, s_bl_fv_cods);
    else if (GCFStruct_AppendFV(resp, secs) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bl_fv_secs);
    else if (GCFStruct_AppendFV(resp, conns) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bl_fv_conns);
    else if (BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bl_common);
}

int BssGap_CallDeviceListGetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cl_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_inval_call);
    else if (g->devListCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cl_busy);
        BssGap_BusyDeviceListGet(g, req);
    } else if (bssgap.names != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_names);
    else if (bssgap.addrs != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_addrs);
    else if (bssgap.cods != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_cods);
    else if (bssgap.secs != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_secs);
    else if (bssgap.conns != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_conns);
    else if (GCFStruct_InitListFV(&g->names, s_name_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_init_names);
    else if (GCFStruct_InitListFV(&g->addrs, s_address_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_init_addrs);
    else if (GCFStruct_InitListFV(&g->cods, s_cod_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_init_cods);
    else if (GCFStruct_InitListFV(&g->secs, s_security_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_init_secs);
    else if (GCFStruct_InitListFV(&g->conns, s_connection_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_init_conns);
    else if (BSS_CreateResp(req, &g->devListCall, BssGap_TimeoutDeviceListGet, g, 10, &g->devListTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cl_hci);
        BssGap_RespDeviceListGet(s_GAP_ERROR_STATE);
    } else {
        g->f20 = 1;
        g->devListMsg.fn = BssGap_ExecDeviceListGet;
        g->devListMsg.arg = g;
        if (BSS_SendMsg(&g->devListMsg) == 0) {
            CDispatcher_SendError2Router(g->owner, s_cl_send);
            BssGap_RespDeviceListGet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
