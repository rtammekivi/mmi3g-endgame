/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    int f04[4];
    union {
        struct GcfNode *child;
        char *name;
    } u;
};

struct GcfHeader {
    char *name;
};

struct Gcf {
    int f00[4];
    struct GcfHeader *hdr;
    int f14;
    struct GcfNode *root;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x5e4 - 0x24];
    struct Gcf *esCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char d_0835fa75[] __asm__("d_0835fa75");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_inval_comp[] __asm__("s_0835f6c0");
extern const char s_inval_call[] __asm__("s_0835f6f8");
extern const char s_busy[] __asm__("s_0835f730");
extern const char s_create[] __asm__("s_0835f768");
extern const char s_hci[] __asm__("s_0835f7ac");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_getServices[] __asm__("s_0835f800");
extern const char s_countServices[] __asm__("s_0835f85c");
extern const char s_emptyServices[] __asm__("s_0835f8c0");
extern const char s_enable_list[] __asm__("s_0835f908");
extern const char s_getEnable[] __asm__("s_0835f914");
extern const char s_countEnable[] __asm__("s_0835f970");
extern const char s_emptyEnable[] __asm__("s_0835f9d4");
extern const char s_differs[] __asm__("s_0835fa1c");
extern const char s_GAP_TRUE[] __asm__("s_0835faf8");
extern const char s_GAP_FALSE[] __asm__("s_0835fb08");
extern const char s_invalidValue[] __asm__("s_0835fb18");
extern const char s_enableFailed[] __asm__("s_0835fb54");
extern const char s_done[] __asm__("s_0835fb90");
extern const char s_exec[] __asm__("s_0835fbcc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_DoneEnabledServicesSet(struct Gcf **call, const char *error) __asm__("FUN_081ab758");
int BDM_EnableService(const char *name, int enable) __asm__("FUN_081d7948");

int BssGap_CallEnabledServicesSetCB(struct BssGap *g, struct Gcf *req) __asm__("FUN_081ab798");

static int ExecEnabledServicesSet(struct GcfNode *services, struct GcfNode *enables)
{
    int ok = 1;
    int n = 0;
    struct GcfNode *svc;
    struct GcfNode *ena;
    const char *res;

    for (ena = enables->u.child, svc = services->u.child; svc != 0; ena = ena->next, svc = svc->next) {        int enable = 0;
        int valid = 1;
        char buf[128];

        buf[0] = d_0835fa75[3];
        memset(buf + 1, 0, 127);
        if (StarRec_PAL_strcmp(ena->u.name, s_GAP_TRUE) == 0)
            enable = 1;
        else if (StarRec_PAL_strcmp(ena->u.name, s_GAP_FALSE) != 0) {
            StarRec_PAL_sprintf(buf, s_invalidValue, ena->u.name, svc->u.name);
            ok = 0;
            valid = 0;
            CDispatcher_SendError2Router(bssgap.owner, buf);
        }
        if (valid == 1 && BDM_EnableService(svc->u.name, enable) != 0) {
            StarRec_PAL_sprintf(buf, s_enableFailed, svc->u.name);
            n++;
            CDispatcher_SendError2Router(bssgap.owner, buf);
        }
    }
    if (n != 0)
        ok = 0;
    res = s_GAP_ERROR_NONE;
    if (ok != 1)
        res = s_GAP_ERROR_DEFAULT;
    if (BssGap_DoneEnabledServicesSet(&bssgap.esCall, res) == 0) {
        ok = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_done);
    }
    return ok;
}

int BssGap_CallEnabledServicesSetCB(struct BssGap *g, struct Gcf *req)
{
    struct GcfNode *services;
    int nServices;
    struct GcfNode *enables = 0;
    int nEnables;
    struct Gcf **call;

    services = 0;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->esCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (GCFStruct_CreateRespHeader(req, call = &g->esCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetNextFV4Name(req->root, s_service_list, &services) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getServices);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_CountListElements(services, &nServices) != 0) {
        CDispatcher_SendError2Router(g->owner, s_countServices);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (nServices == 0) {
        CDispatcher_SendError2Router(g->owner, s_emptyServices);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetNextFV4Name(req->root, s_enable_list, &enables) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getEnable);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_CountListElements(enables, &nEnables) != 0) {
        CDispatcher_SendError2Router(g->owner, s_countEnable);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (nEnables == 0) {
        CDispatcher_SendError2Router(g->owner, s_emptyEnable);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else if (nServices != nEnables) {
        CDispatcher_SendError2Router(g->owner, s_differs);
        BssGap_DoneEnabledServicesSet(call, s_GAP_ERROR_DEFAULT);
    } else {
        g->f20 = 1;
        if (!ExecEnabledServicesSet(services, enables))
            CDispatcher_SendError2Router(bssgap.owner, s_exec);
    }
    BSS_Unlock();
    return 0;
}
