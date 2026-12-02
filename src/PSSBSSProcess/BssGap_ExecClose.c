/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGapDev {
    int f00;
    int f04;
    void *req;
};

struct BssGap {
    void *owner;
    char pad04[0x20 - 0x04];
    int hciUsed;
    char pad24[0x2c - 0x24];
    int nconn;
    char pad30[0x54 - 0x30];
    void *sendDataReq;
    char pad58[0x64 - 0x58];
    void *openReq;
    char pad68[0x84 - 0x68];
    void *versionReq;
    char pad88[0x94 - 0x88];
    void *localAddressReq;
    char pad98[0xa4 - 0x98];
    void *localNameReq;
    char pada8[0x1a8 - 0xa8];
    void *codReq;
    char pad1ac[0x1b4 - 0x1ac];
    void *accessibilityReq;
    char pad1b8[0x1c8 - 0x1b8];
    void *securityModeReq;
    char pad1cc[0x1d8 - 0x1cc];
    void *connectionRoleReq;
    void *linkPolicyReq;
    char pad1e0[0x1ec - 0x1e0];
    void *passkeyReq;
    char pad1f0[0x20c - 0x1f0];
    struct BssGapDev connect;
    char pad218[0x21c - 0x218];
    struct BssGapDev disconnect;
    char pad228[0x23c - 0x228];
    void *searchReq;
    char pad240[0x264 - 0x240];
    void *deviceListReq;
    char pad268[0x288 - 0x268];
    void *deviceAddReq;
    char pad28c[0x2ac - 0x28c];
    void *deviceRemoveReq;
    char pad2b0[0x2c8 - 0x2b0];
    void *trustReq;
    char pad2cc[0x2d4 - 0x2cc];
    void *remoteNameReq;
    char pad2d8[0x50c - 0x2d8];
    void *serviceListReq;
    char pad510[0x530 - 0x510];
    void *serviceQueryReq;
    char pad534[0x58c - 0x534];
    void *serviceConnectReq;
    char pad590[0x598 - 0x590];
    void *serviceConnectedReq;
    void *serviceDisconnectReq;
    char pad5a0[0x5a8 - 0x5a0];
    void *serviceDisconnectedReq;
    void *serviceRejectReq;
    char pad5b0[0x5c0 - 0x5b0];
    void *radioStatusReq;
    char pad5c4[0x5c8 - 0x5c4];
    void *historyReq;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_REASON_OTHER[] __asm__("s_08365938");
extern const char s_ec_msg[] __asm__("s_08365834");
extern const char s_ec_ud[] __asm__("s_0836585c");
extern const char s_ec_dlcb[] __asm__("s_0836587c");
extern const char s_ec_dldeinit[] __asm__("s_083658ac");
extern const char s_ec_sdap[] __asm__("s_083658d0");
extern const char s_ec_bdm[] __asm__("s_083658f4");
extern const char s_ec_shutdown[] __asm__("s_08365914");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BSS_Shutdown(void) __asm__("FUN_081a8d0c");
int BssGap_CloseBDM(void) __asm__("FUN_081a9828");
int BssGap_CloseSDAP(void) __asm__("FUN_081a9900");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int bt_devClearHandler(void) __asm__("FUN_081e0738");
int db_deinit(void) __asm__("FUN_081e1d9c");
int BssGap_RespSendData(const char *error) __asm__("FUN_081aa52c");
int BssGap_RespOpen(const char *error) __asm__("FUN_081aa58c");
int BssGap_RespVersionGet(const char *error, const char *sw, const char *stackMan, const char *stackSw, const char *bbHw, const char *bbSw) __asm__("FUN_081ab2e0");
int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214");
int BssGap_RespLocalNameSet(const char *error) __asm__("FUN_081aa6c4");
int BssGap_RespClassOfDeviceSet(const char *error) __asm__("FUN_081aa760");
int BssGap_RespAccessibilitySet(const char *error) __asm__("FUN_081aa7c4");
int BssGap_RespSecurityModeSet(const char *error) __asm__("FUN_081aa860");
int BssGap_DoneConnectionRoleSet(void **call, const char *error) __asm__("FUN_081ac87c");
int BssGap_RespLinkPolicySet(const char *error) __asm__("FUN_081aa8fc");
int BssGap_RespPasskeySet(const char *error) __asm__("FUN_081aa960");
int BssGap_DoneDeviceConnect(struct BssGapDev *d, const char *error) __asm__("FUN_081ae960");
int BssGap_DoneDeviceDisconnect(struct BssGapDev *d, const char *error) __asm__("FUN_081aebfc");
int BssGap_RespDeviceSearch(const char *error, int num) __asm__("FUN_081ad3b0");
int BssGap_RespDeviceListGet(const char *error) __asm__("FUN_081aaa14");
int BssGap_RespDeviceAdd(const char *error) __asm__("FUN_081aab94");
int BssGap_RespDeviceRemove(const char *error) __asm__("FUN_081aac3c");
int BssGap_RespDeviceTrustSet(const char *error) __asm__("FUN_081aace4");
int BssGap_RespRemoteNameSet(const char *error) __asm__("FUN_081aad48");
int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d) __asm__("FUN_081af7dc");
int BssGap_RespServiceListQuery(const char *error, int num, void *list) __asm__("FUN_081af288");
int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");
int BssGap_RespServiceConnected(const char *error) __asm__("FUN_081aae9c");
int BssGap_RespServiceDisconnect(const char *error, const char *reason) __asm__("FUN_081aaf00");
int BssGap_RespServiceDisconnected(const char *error) __asm__("FUN_081aafcc");
int BssGap_RespServiceReject(const char *error) __asm__("FUN_081ab030");
int BssGap_RespRadioStatusGet(const char *error, int num, void *e) __asm__("FUN_081adc48");
int BssGap_RespConnectionHistoryGet(const char *error) __asm__("FUN_081ab0d4");
int BssGap_RespClose(const char *error) __asm__("FUN_081aa628");

void BssGap_ExecClose(struct BssMsg *m) __asm__("FUN_081af8b8");

void BssGap_ExecClose(struct BssMsg *m)
{
    struct BssGap *g;
    int i;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_ec_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_ec_ud);
        return;
    }
    if (bt_devClearHandler() == 0)
        CDispatcher_SendError2Router(g->owner, s_ec_dlcb);
    else if (db_deinit() == 0)
        CDispatcher_SendError2Router(g->owner, s_ec_dldeinit);
    if (BssGap_CloseSDAP() == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ec_sdap);
    if (BssGap_CloseBDM() == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ec_bdm);
    if (BSS_Shutdown() == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ec_shutdown);
    for (i = 1; i <= bssgap.nconn; i++)
        BssGap_RemoveServiceConnection(i);
    if (bssgap.sendDataReq != 0)
        BssGap_RespSendData(s_GAP_ERROR_DEFAULT);
    if (bssgap.openReq != 0)
        BssGap_RespOpen(s_GAP_ERROR_DEFAULT);
    if (bssgap.versionReq != 0)
        BssGap_RespVersionGet(s_GAP_ERROR_DEFAULT, s_empty, s_empty, s_empty, s_empty, s_empty);
    if (bssgap.localAddressReq != 0)
        BssGap_RespLocalAddressGet(s_GAP_ERROR_DEFAULT, s_empty);
    if (bssgap.localNameReq != 0)
        BssGap_RespLocalNameSet(s_GAP_ERROR_DEFAULT);
    if (bssgap.codReq != 0)
        BssGap_RespClassOfDeviceSet(s_GAP_ERROR_DEFAULT);
    if (bssgap.accessibilityReq != 0)
        BssGap_RespAccessibilitySet(s_GAP_ERROR_DEFAULT);
    if (bssgap.securityModeReq != 0)
        BssGap_RespSecurityModeSet(s_GAP_ERROR_DEFAULT);
    if (bssgap.connectionRoleReq != 0)
        BssGap_DoneConnectionRoleSet(&bssgap.connectionRoleReq, s_GAP_ERROR_DEFAULT);
    if (bssgap.linkPolicyReq != 0)
        BssGap_RespLinkPolicySet(s_GAP_ERROR_DEFAULT);
    if (bssgap.passkeyReq != 0)
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    if (bssgap.connect.req != 0)
        BssGap_DoneDeviceConnect(&bssgap.connect, s_GAP_ERROR_DEFAULT);
    if (bssgap.disconnect.req != 0)
        BssGap_DoneDeviceDisconnect(&bssgap.disconnect, s_GAP_ERROR_DEFAULT);
    if (bssgap.searchReq != 0)
        BssGap_RespDeviceSearch(s_GAP_ERROR_DEFAULT, -1);
    if (bssgap.deviceListReq != 0)
        BssGap_RespDeviceListGet(s_GAP_ERROR_DEFAULT);
    if (bssgap.deviceAddReq != 0)
        BssGap_RespDeviceAdd(s_GAP_ERROR_DEFAULT);
    if (bssgap.deviceRemoveReq != 0)
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
    if (bssgap.trustReq != 0)
        BssGap_RespDeviceTrustSet(s_GAP_ERROR_DEFAULT);
    if (bssgap.remoteNameReq != 0)
        BssGap_RespRemoteNameSet(s_GAP_ERROR_DEFAULT);
    if (bssgap.serviceListReq != 0)
        BssGap_RespServiceListGet(s_GAP_ERROR_DEFAULT, 0, 0, 0, 0);
    if (bssgap.serviceQueryReq != 0)
        BssGap_RespServiceListQuery(s_GAP_ERROR_DEFAULT, 0, 0);
    if (bssgap.serviceConnectReq != 0)
        BssGap_RespServiceConnect(s_GAP_ERROR_DEFAULT);
    if (bssgap.serviceConnectedReq != 0)
        BssGap_RespServiceConnected(s_GAP_ERROR_DEFAULT);
    if (bssgap.serviceDisconnectReq != 0)
        BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
    if (bssgap.serviceDisconnectedReq != 0)
        BssGap_RespServiceDisconnected(s_GAP_ERROR_DEFAULT);
    if (bssgap.serviceRejectReq != 0)
        BssGap_RespServiceReject(s_GAP_ERROR_DEFAULT);
    if (bssgap.radioStatusReq != 0)
        BssGap_RespRadioStatusGet(s_GAP_ERROR_DEFAULT, 0, 0);
    if (bssgap.historyReq != 0)
        BssGap_RespConnectionHistoryGet(s_GAP_ERROR_DEFAULT);
    BssGap_RespClose(s_GAP_ERROR_NONE);
    bssgap.hciUsed = 0;
}
