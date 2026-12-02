/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapSvcConn {
    int active;
    const char *device;
    const char *instance;
    const char *address;
    const char *service;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x30 - 0x24];
    int connCount;
    char pad34[0x6c - 0x34];
    struct BssMsg closeMsg;
    void *closeReq;
    char pad78[0x58c - 0x78];
    void *connReq;
    void *connTimer;
    int connHandle;
    char pad598[0x59c - 0x598];
    void *discReq;
    void *discTimer;
    int discHandle;
    void *discResp;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_handle[] __asm__("s_0836649c");
extern const char s_error[] __asm__("s_0835de5c");
extern const char s_reason[] __asm__("s_0835eb04");
extern const char s_device[] __asm__("s_08369134");
extern const char s_instance[] __asm__("s_08369198");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service[] __asm__("s_08366818");
extern const char s_evnt[] __asm__("s_0835cb0c");
extern const char s_inval_comp[] __asm__("s_08368d44");
extern const char s_create[] __asm__("s_08368d7c");
extern const char s_hci[] __asm__("s_08368dc0");
extern const char s_get_handle[] __asm__("s_08368e04");
extern const char s_get_error[] __asm__("s_08368e5c");
extern const char s_get_reason[] __asm__("s_08368eb8");
extern const char s_getconn[] __asm__("s_08368f14");
extern const char s_inactive[] __asm__("s_08368f50");
extern const char s_ev_device[] __asm__("s_08368f8c");
extern const char s_ev_instance[] __asm__("s_08368fd4");
extern const char s_ev_address[] __asm__("s_08369020");
extern const char s_ev_service[] __asm__("s_08369068");
extern const char s_ev_reason[] __asm__("s_083690b0");
extern const char s_ev_create[] __asm__("s_083690f8");
extern const char s_ev_append_device[] __asm__("s_0836913c");
extern const char s_ev_append_instance[] __asm__("s_083691a4");
extern const char s_ev_append_address[] __asm__("s_08369200");
extern const char s_ev_append_service[] __asm__("s_0836925c");
extern const char s_ev_append_reason[] __asm__("s_083692b8");
extern const char s_ev_send[] __asm__("s_08369310");
extern const char s_evnt_failed[] __asm__("s_08369358");
extern const char s_resp_failed[] __asm__("s_08369398");
extern const char s_sendmsg[] __asm__("s_083693d8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int BssGap_RespServiceDisconnect(const char *error, const char *reason) __asm__("FUN_081aaf00");
int BssGap_RespServiceDisconnected(const char *error) __asm__("FUN_081aafcc");
void BssGap_ExecClose(struct BssMsg *m) __asm__("FUN_081af8b8");
struct BssGapSvcConn *BssGap_GetServiceConnection(int id) __asm__("FUN_081b033c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_CallServiceDisconnectedCB(struct BssGap *g, void *req) __asm__("FUN_081b28c0");

static int EvntServiceDisconnected(const char *device, const char *instance, const char *address, const char *service,
                                   const char *reason)
{
    int ok = 0;
    int sent;
    void *iter;
    void *evnt;
    const char *dest;

    if (device == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_device);
    else if (instance == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_instance);
    else if (address == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_address);
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_service);
    else if (reason == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_reason);
    else {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
            evnt = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_create);
            else if (GCFStruct_AppendStringFV(evnt, s_device, device) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_append_device);
            else if (GCFStruct_AppendStringFV(evnt, s_instance, instance) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_append_instance);
            else if (GCFStruct_AppendStringFV(evnt, s_address, address) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_append_address);
            else if (GCFStruct_AppendStringFV(evnt, s_service, service) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_append_service);
            else if (GCFStruct_AppendIdentFV(evnt, s_reason, reason) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ev_append_reason);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_ev_send);
            } else
                sent = 1;
            ok = ok && sent;
        }
    }
    return ok;
}

int BssGap_CallServiceDisconnectedCB(struct BssGap *g, void *req)
{
    int *handle = 0;
    const char *error = 0;
    const char *reason = 0;
    struct BssGapSvcConn *conn;
    int ok;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (GCFStruct_CreateRespHeader(req, &bssgap.discResp) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceDisconnected(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetInteger(req, s_handle, &handle) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_handle);
        BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_error, &error) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_error);
        BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_reason, &reason) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_reason);
        BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        conn = BssGap_GetServiceConnection(*handle);
        if (conn == 0) {
            CDispatcher_SendError2Router(g->owner, s_getconn);
            BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
        } else if (conn->active == 0) {
            CDispatcher_SendError2Router(g->owner, s_inactive);
            BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
        } else {
            ok = 1;
            if (bssgap.connReq != 0 && *handle == bssgap.connHandle)
                bssgap.connHandle = -1;
            else {
                if (EvntServiceDisconnected(conn->device, conn->instance, conn->address, conn->service, reason) == 0) {
                    CDispatcher_SendError2Router(bssgap.owner, s_evnt_failed);
                    BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
                    ok = 0;
                }
                if (bssgap.discReq != 0 && bssgap.discHandle == *handle
                    && BssGap_RespServiceDisconnect(error, reason) == 0) {
                    CDispatcher_SendError2Router(bssgap.owner, s_resp_failed);
                    BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
                    ok = 0;
                }
            }
            BssGap_RemoveServiceConnection(*handle);
            if (ok == 1) {
                BssGap_RespServiceDisconnected(s_GAP_ERROR_NONE);
                if (bssgap.closeReq != 0 && bssgap.connCount == 0) {
                    bssgap.closeMsg.arg = &bssgap;
                    bssgap.closeMsg.fn = BssGap_ExecClose;
                    if (BSS_SendMsg(&bssgap.closeMsg) == 0)
                        CDispatcher_SendError2Router(bssgap.owner, s_sendmsg);
                }
            }
        }
    }
    BSS_Unlock();
    return 0;
}
