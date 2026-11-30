/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapSvcConn {
    int active;
    int f04;
    int f08;
    void *addr;
};

struct BssGapNameGet {
    char pad00[0x2c];
    struct BssMsg msg;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x3bc - 0x44];
    struct BssGapNameGet ng;
    char pad3f0[0x58c - 0x3f0];
    void *connReq;
    void *connTimer;
    int connHandle;
    void *connResp;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_handle[] __asm__("s_0836649c");
extern const char s_error[] __asm__("s_0835de5c");
extern const char s_inval_comp[] __asm__("s_08366350");
extern const char s_create[] __asm__("s_08366384");
extern const char s_notbusy[] __asm__("s_083663c4");
extern const char s_reset[] __asm__("s_08366410");
extern const char s_hci[] __asm__("s_0836645c");
extern const char s_get_handle[] __asm__("s_083664a4");
extern const char s_inval_handle[] __asm__("s_083664f8");
extern const char s_get_error[] __asm__("s_08366524");
extern const char s_getconn[] __asm__("s_0836657c");
extern const char s_inactive[] __asm__("s_083665b8");
extern const char s_sendmsg[] __asm__("s_083665f4");
extern const char s_discovery[] __asm__("s_08366624");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int BssGap_ExecServiceDiscovery(void *addr) __asm__("FUN_081a9a38");
int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");
int BssGap_RespServiceConnected(const char *error) __asm__("FUN_081aae9c");
struct BssGapSvcConn *BssGap_GetServiceConnection(int id) __asm__("FUN_081b033c");
void BssGap_ExecRemoteNameGet(struct BssMsg *m) __asm__("FUN_081b03dc");

int BssGap_CallServiceConnectedCB(struct BssGap *g, void *req) __asm__("FUN_081b0468");

static int SendRemoteNameGet(struct BssGapNameGet *ng, struct BssGap *g)
{
    ng->msg.arg = g;
    ng->msg.fn = BssGap_ExecRemoteNameGet;
    return BSS_SendMsg(&ng->msg);
}

int BssGap_CallServiceConnectedCB(struct BssGap *g, void *req)
{
    int *handle = 0;
    const char *error = 0;
    struct BssGapSvcConn *conn;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (GCFStruct_CreateRespHeader(req, &bssgap.connResp) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->connReq == 0) {
        CDispatcher_SendError2Router(g->owner, s_notbusy);
        BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceConnected(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetInteger(req, s_handle, &handle) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_handle);
        BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
    } else if (g->connHandle != *handle) {
        CDispatcher_SendError2Router(g->owner, s_inval_handle);
        BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_error, &error) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_error);
        BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        conn = BssGap_GetServiceConnection(*handle);
        if (conn == 0) {
            CDispatcher_SendError2Router(g->owner, s_getconn);
            BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
        } else if (conn->active == 0) {
            CDispatcher_SendError2Router(g->owner, s_inactive);
            BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
        } else {
            if (StarRec_PAL_strcmp(error, s_GAP_ERROR_NONE) != 0) {
                BssGap_RespServiceConnect(error);
                BssGap_RemoveServiceConnection(*handle);
            } else {
                if (SendRemoteNameGet(&g->ng, g) == 0)
                    CDispatcher_SendError2Router(g->owner, s_sendmsg);
                if (BssGap_ExecServiceDiscovery(conn->addr) == 0) {
                    CDispatcher_SendInfo2Router(g->owner, s_discovery);
                    BssGap_RespServiceConnect(s_GAP_ERROR_NONE);
                }
            }
            BssGap_RespServiceConnected(s_GAP_ERROR_NONE);
        }
    }
    BSS_Unlock();
    return 0;
}
