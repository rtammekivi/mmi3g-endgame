/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssDev {
    char pad[0x18];
    int f24;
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
    char pad44[0x1e0 - 0x44];
    void *devs;
    struct BssMsg pkMsg;
    void *pkCall;
    void *pkTimer;
    char passkey[20];
    int pkTrust;
};

struct BdmPasskeyMsg {
    int type;
    char *passkey;
    int len;
    int trust;
    int pad[5];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_NO_PASSKEY[] __asm__("s_0835e468");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_ep_msg[] __asm__("s_08361d70");
extern const char s_ep_ud[] __asm__("s_08361d9c");
extern const char s_ep_bdm[] __asm__("s_08361dc0");
extern const char s_ep_write[] __asm__("s_08361de8");
extern const char s_cp_inval_comp[] __asm__("s_08361e10");
extern const char s_cp_inval_call[] __asm__("s_08361e40");
extern const char s_cp_busy[] __asm__("s_08361e70");
extern const char s_cp_reset[] __asm__("s_08361ea0");
extern const char s_cp_create[] __asm__("s_08361ee4");
extern const char s_cp_hci[] __asm__("s_08361f14");
extern const char s_cp_get_addr[] __asm__("s_08361f50");
extern const char s_passkey[] __asm__("s_08361fa0");
extern const char s_cp_get_pk[] __asm__("s_08361fa8");
extern const char s_cp_pk_long[] __asm__("s_08361ff8");
extern const char s_authentication[] __asm__("s_08362030");
extern const char s_cp_get_auth[] __asm__("s_08362040");
extern const char s_AUTH_ACCEPT[] __asm__("s_0836209c");
extern const char s_AUTH_REJECT[] __asm__("s_083620bc");
extern const char s_cp_val_auth[] __asm__("s_083620dc");
extern const char s_trust[] __asm__("s_08362124");
extern const char s_cp_get_trust[] __asm__("s_0836212c");
extern const char s_TRUST_GRANT[] __asm__("s_0836217c");
extern const char s_TRUST_REVOKE[] __asm__("s_08362190");
extern const char s_cp_val_trust[] __asm__("s_083621a8");
extern const char s_cp_search[] __asm__("s_083621e4");
extern const char s_cp_nomatch[] __asm__("s_08362234");
extern const char s_cp_remote[] __asm__("s_0836227c");
extern const char s_cp_send[] __asm__("s_083622a8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespPasskeySet(const char *error) __asm__("FUN_081aa960");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ctx), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_LL_search(void *list, void *item, const void *key, void *cmp) __asm__("FUN_08047fe4");
int BssGap_CompareName(void *a, const char *b) __asm__("FUN_081a9958");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_TimeoutPasskeySet(void *ud) __asm__("FUN_081acfd0");

void BssGap_ExecPasskeySet(struct BssMsg *m) __asm__("FUN_081ad00c");
int BssGap_CallPasskeySetCB(struct BssGap *g, void *req) __asm__("FUN_081ad0e4");

void BssGap_ExecPasskeySet(struct BssMsg *m)
{
    struct BssGap *g;
    struct BdmPasskeyMsg msg;
    char *pk;
    int len;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_ep_msg);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_ep_ud);
        return;
    }
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_ep_bdm);
    } else {
        pk = 0;
        len = 0;
        if (StarRec_PAL_strcmp(bssgap.passkey, s_NO_PASSKEY) != 0) {
            pk = bssgap.passkey;
            len = StarRec_PAL_strlen(bssgap.passkey);
        }
        msg.type = 5;
        msg.trust = bssgap.pkTrust;
        msg.passkey = pk;
        msg.len = len;
        if (io_write(g->bdm, &msg, 0) == 0) {
            BssGap_RespPasskeySet(s_GAP_ERROR_NONE);
            return;
        }
        CDispatcher_SendError2Router(g->owner, s_ep_write);
    }
    BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
}

int BssGap_CallPasskeySetCB(struct BssGap *g, void *req)
{
    const char *addr;
    const char *pk;
    const char *auth;
    const char *trust;
    struct BssDev *dev;

    pk = 0;
    addr = 0;
    auth = 0;
    trust = 0;
    dev = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cp_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cp_inval_call);
    else if (g->pkCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cp_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cp_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->pkCall, BssGap_TimeoutPasskeySet, g, 10, &g->pkTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_cp_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cp_hci);
        BssGap_RespPasskeySet(s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetString(req, s_address, &addr) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cp_get_addr);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetString(req, s_passkey, &pk) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cp_get_pk);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strlen(pk) > 16) {
        CDispatcher_SendError2Router(g->owner, s_cp_pk_long);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_authentication, &auth) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cp_get_auth);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(auth, s_AUTH_ACCEPT) != 0
               && StarRec_PAL_strcmp(auth, s_AUTH_REJECT) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cp_val_auth);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_trust, &trust) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cp_get_trust);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(trust, s_TRUST_GRANT) != 0
               && StarRec_PAL_strcmp(trust, s_TRUST_REVOKE) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cp_val_trust);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (StarRec_LL_search(bssgap.devs, &dev, addr, BssGap_CompareName) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cp_search);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (dev == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cp_nomatch);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else if (dev->f24 == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cp_remote);
        BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
    } else {
        bssgap.f20 = 1;
        if (StarRec_PAL_strcmp(auth, s_AUTH_ACCEPT) == 0)
            StarRec_PAL_strcpy(bssgap.passkey, pk);
        else
            StarRec_PAL_strcpy(bssgap.passkey, s_NO_PASSKEY);
        bssgap.pkTrust = dev->f24;
        bssgap.pkMsg.fn = BssGap_ExecPasskeySet;
        bssgap.pkMsg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.pkMsg) == 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_cp_send);
            BssGap_RespPasskeySet(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
