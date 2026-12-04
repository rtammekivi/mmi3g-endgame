/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct bt_service {
    int (*enable)(const char *name);
    int (*disable)(void);
    void (*reset)(void);
    const char *name;
    int f16;
    int def;
    int value;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x5e8 - 0x24];
    void *ssCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_GAP_TRUE[] __asm__("s_0835faf8");
extern const char s_GAP_FALSE[] __asm__("s_0835fb08");
extern const char s_enable_list[] __asm__("s_0835f908");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_inval_comp[] __asm__("s_0835fd90");
extern const char s_inval_call[] __asm__("s_0835fdc8");
extern const char s_busy[] __asm__("s_0835fe04");
extern const char s_create[] __asm__("s_0835fe3c");
extern const char s_hci[] __asm__("s_0835fe80");
extern const char s_init_enable[] __asm__("s_0835fec4");
extern const char s_init_service[] __asm__("s_0835ff10");
extern const char s_driverlist[] __asm__("s_0835ff5c");
extern const char s_append_enable[] __asm__("s_0835ff94");
extern const char s_append_service[] __asm__("s_0835ffe8");
extern const char s_done[] __asm__("s_0836003c");
extern const char s_exec[] __asm__("s_0836007c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_DoneSupportedServicesGet(void **call, const char *error, void *enList, void *svcList)
    __asm__("FUN_081aba6c");
struct bt_service *bt_getServices(unsigned int *count) __asm__("FUN_081d7bc4");

int BssGap_CallSupportedServicesGetCB(struct BssGap *g, void *req) __asm__("FUN_081abb58");

static int ExecSupportedServicesGet(void **call)
{
    unsigned int count;
    void *en;
    void *svc;
    int ok = 1;
    register int z __asm__("r0") = 0;
    unsigned int i;
    struct bt_service *s;

    count = z;
    en = (void *)z;
    svc = (void *)z;

    if (GCFStruct_InitListFV(&en, s_enable_list) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_init_enable);
        ok = 0;
    } else if (GCFStruct_InitListFV(&svc, s_service_list) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_init_service);
        ok = 0;
    } else if ((s = bt_getServices(&count)) == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_driverlist);
        ok = 0;
    } else {
        for (i = 0; i < count; i++) {
            if (GCFStruct_AppendIdentListFV(en, s[i].value == 1 ? s_GAP_TRUE : s_GAP_FALSE) != 0) {
                CDispatcher_SendError2Router(bssgap.owner, s_append_enable);
                ok = 0;
                break;
            }
            if (StringList_Append(svc, s[i].name) != 0) {
                CDispatcher_SendError2Router(bssgap.owner, s_append_service);
                ok = 0;
                break;
            }
        }
    }
    if (!ok) {
        if (en != 0) {
            StringList_Destroy(en);
            en = 0;
        }
        if (svc != 0) {
            StringList_Destroy(svc);
            svc = 0;
        }
    }
    if (BssGap_DoneSupportedServicesGet(call, ok == 1 ? s_GAP_ERROR_NONE : s_GAP_ERROR_DEFAULT, en, svc) == 0) {
        ok = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_done);
    }
    return ok;
}

int BssGap_CallSupportedServicesGetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->ssCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        if (GCFStruct_CreateRespHeader(req, &g->ssCall) == 0)
            BssGap_DoneSupportedServicesGet(&g->ssCall, s_GAP_ERROR_BUSY, 0, 0);
        else
            CDispatcher_SendError2Router(g->owner, s_create);
    } else if (GCFStruct_CreateRespHeader(req, &g->ssCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_DoneSupportedServicesGet(&g->ssCall, s_GAP_ERROR_STATE, 0, 0);
    } else {
        g->f20 = 1;
        if (!ExecSupportedServicesGet(&g->ssCall))
            CDispatcher_SendError2Router(bssgap.owner, s_exec);
    }
    BSS_Unlock();
    return 0;
}
