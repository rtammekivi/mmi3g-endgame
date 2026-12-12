/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=12 */
struct BssGapSvcConn {
    int used;
    char *device;
    char *instance;
    char *address;
    char *service;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x2c - 0x24];
    int maxConn;
    int connCount;
    struct BssGapSvcConn *conns;
    char pad38[0x23c - 0x38];
    void *searchReq;
    char pad240[0x3f0 - 0x240];
    char remoteAddr[20];
    int remoteNameDone;
    char pad408[0x58c - 0x408];
    void *connReq;
    void *connTimer;
    int connHandle;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_device[] __asm__("s_08369134");
extern const char s_instance[] __asm__("s_08369198");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service[] __asm__("s_08366818");
extern const char s_handle[] __asm__("s_0836649c");
extern const char s_evnt[] __asm__("s_0836a048");
extern const char s_inval_comp[] __asm__("s_08369a18");
extern const char s_inval_call[] __asm__("s_08369a4c");
extern const char s_busy[] __asm__("s_08369a80");
extern const char s_search_busy[] __asm__("s_08369ab4");
extern const char s_create[] __asm__("s_08369af4");
extern const char s_hci[] __asm__("s_08369b28");
extern const char s_get_device[] __asm__("s_08369b68");
extern const char s_get_instance[] __asm__("s_08369bbc");
extern const char s_get_address[] __asm__("s_08369c10");
extern const char s_get_service[] __asm__("s_08369c64");
extern const char s_active[] __asm__("s_08369cb8");
extern const char s_add_list[] __asm__("s_08369cf4");
extern const char s_add_full[] __asm__("s_08369d30");
extern const char s_add_noentry[] __asm__("s_08369d6c");
extern const char s_add_device[] __asm__("s_08369dac");
extern const char s_add_instance[] __asm__("s_08369de8");
extern const char s_add_address[] __asm__("s_08369e24");
extern const char s_add_service[] __asm__("s_08369e60");
extern const char s_add_failed[] __asm__("s_08369e9c");
extern const char s_ev_device[] __asm__("s_08369ed4");
extern const char s_ev_instance[] __asm__("s_08369f18");
extern const char s_ev_address[] __asm__("s_08369f5c");
extern const char s_ev_service[] __asm__("s_08369fa0");
extern const char s_ev_handle[] __asm__("s_08369fe4");
extern const char s_ev_create[] __asm__("s_0836a060");
extern const char s_ev_append_instance[] __asm__("s_0836a098");
extern const char s_ev_append_address[] __asm__("s_0836a0f0");
extern const char s_ev_append_service[] __asm__("s_0836a148");
extern const char s_ev_append_handle[] __asm__("s_0836a1a0");
extern const char s_ev_send[] __asm__("s_0836a1f4");
extern const char s_evnt_failed[] __asm__("s_0836a238");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *g), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int BssGap_StrDup(const char *s, char **out) __asm__("FUN_081a97d4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");
int BssGap_GetServiceConnectionHandle(const char *device, const char *instance, const char *address, const char *service) __asm__("FUN_081b0270");
void BssGap_TimeoutServiceConnect(struct BssGap *g) __asm__("FUN_081b0394");

void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service);
int BssGap_CallServiceConnectCB(struct BssGap *g, void *req) __asm__("FUN_081b304c");

static int AddServiceConnection(const char *device, const char *instance, const char *address, const char *service)
{
    int id = -1;
    int i;

    if (bssgap.conns == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_add_list);
    else if (bssgap.connCount >= bssgap.maxConn)
        CDispatcher_SendError2Router(bssgap.owner, s_add_full);
    else {
        for (i = 0; i < bssgap.maxConn; i++) {
            if (bssgap.conns[i].used == 0) {
                id = i + 1;
                break;
            }
        }
        if (id == -1)
            CDispatcher_SendError2Router(bssgap.owner, s_add_noentry);
        else if (BssGap_StrDup(device, &bssgap.conns[i].device) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_device);
        else if (BssGap_StrDup(instance, &bssgap.conns[i].instance) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_instance);
        else if (BssGap_StrDup(address, &bssgap.conns[i].address) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_address);
        else if (BssGap_StrDup(service, &bssgap.conns[i].service) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_add_service);
        else {
            bssgap.conns[i].used = 1;
            bssgap.connCount++;
        }
    }
    return id;
}

static int EvntServiceConnect(const char *device, const char *instance, const char *address, const char *service,
                              int handle)
{
    int ok = 0;
    void *evnt = 0;

    if (device == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_device);
    else if (instance == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_instance);
    else if (address == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_address);
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_service);
    else if (handle <= 0 || bssgap.maxConn < handle)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_handle);
    else if (GCFStruct_CreateEvnt(device, s_evnt, &evnt) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_create);
    else if (GCFStruct_AppendStringFV(evnt, s_instance, instance) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_append_instance);
    else if (GCFStruct_AppendStringFV(evnt, s_address, address) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_append_address);
    else if (GCFStruct_AppendStringFV(evnt, s_service, service) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_append_service);
    else if (GCFStruct_AppendIntFV(evnt, s_handle, handle) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_append_handle);
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(bssgap.owner, s_ev_send);
    } else
        ok = 1;
    return ok;
}

int BssGap_CallServiceConnectCB(struct BssGap *g, void *req)
{
    const char *device = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int handle = 0;
    int code = 9;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->connReq != 0) {
        code = 1;
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->searchReq != 0) {
        code = 2;
        CDispatcher_SendInfo2Router(g->owner, s_search_busy);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->connReq, BssGap_TimeoutServiceConnect, g, 120, &g->connTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        code = 3;
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceConnect(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_device, &device) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_device);
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_instance, &instance) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_instance);
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_address);
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_service, &service) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_service);
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    } else if ((handle = BssGap_GetServiceConnectionHandle(device, instance, address, service)) > 0) {
        a2dp_dbg_gap("gapconn", 4, handle, service);
        code = -1;
        CDispatcher_SendError2Router(g->owner, s_active);
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        handle = AddServiceConnection(device, instance, address, service);
        if (handle <= 0) {
            a2dp_dbg_gap("gapconn", 5, handle, service);
            code = -1;
            CDispatcher_SendError2Router(bssgap.owner, s_add_failed);
            BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
        } else if (EvntServiceConnect(device, instance, address, service, handle) == 0) {
            a2dp_dbg_gap("gapconn", 6, handle, service);
            code = -1;
            BssGap_RemoveServiceConnection(handle);
            CDispatcher_SendError2Router(bssgap.owner, s_evnt_failed);
            BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
        } else {
            code = 0;
            bssgap.connHandle = handle;
            StarRec_PAL_strcpy(bssgap.remoteAddr, address);
            bssgap.remoteNameDone = 0;
        }
    }
    if (code >= 0)
        a2dp_dbg_gap("gapconn", code, handle, service);
    BSS_Unlock();
    return 0;
}
