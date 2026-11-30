/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct hist_entry {
    char address[18];
    char service[1];
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x5c8 - 0x24];
    void *histCall;
    void *addrList;
    void *svcList;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_address_list[] __asm__("s_08362e20");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_inval_comp[] __asm__("s_0836706c");
extern const char s_inval_call[] __asm__("s_083670a4");
extern const char s_addr_notempty[] __asm__("s_083670e0");
extern const char s_svc_notempty[] __asm__("s_0836711c");
extern const char s_addr_init[] __asm__("s_08367158");
extern const char s_svc_init[] __asm__("s_083671a8");
extern const char s_create[] __asm__("s_083671f8");
extern const char s_hci[] __asm__("s_0836723c");
extern const char s_addr_noinit[] __asm__("s_08367280");
extern const char s_svc_noinit[] __asm__("s_083672c0");
extern const char s_record[] __asm__("s_08367300");
extern const char s_addr_append[] __asm__("s_08367338");
extern const char s_svc_append[] __asm__("s_0836738c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespConnectionHistoryGet(const char *error) __asm__("FUN_081ab0d4");
unsigned history_count(void) __asm__("FUN_081e11a0");
struct hist_entry *history_get(unsigned i) __asm__("FUN_081e11b8");

int BssGap_CallConnectionHistoryGetCB(struct BssGap *g, void *req) __asm__("FUN_081b0d30");

static void ExecConnectionHistoryGet(void)
{
    unsigned int i;
    unsigned int n;
    struct hist_entry *e;

    if (bssgap.addrList == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_addr_noinit);
    else if (bssgap.svcList == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_svc_noinit);
    else {
        n = history_count();
        for (i = 0; i < n; i++) {
            e = history_get(i);
            if (e == 0)
                CDispatcher_SendError2Router(bssgap.owner, s_record);
            else if (StringList_Append(bssgap.addrList, e->address) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_addr_append);
            else if (StringList_Append(bssgap.svcList, e->service) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_svc_append);
        }
        BssGap_RespConnectionHistoryGet(s_GAP_ERROR_NONE);
    }
}

int BssGap_CallConnectionHistoryGetCB(struct BssGap *g, void *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->addrList != 0)
        CDispatcher_SendError2Router(g->owner, s_addr_notempty);
    else if (g->svcList != 0)
        CDispatcher_SendError2Router(g->owner, s_svc_notempty);
    else if (GCFStruct_InitListFV(&g->addrList, s_address_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_addr_init);
    else if (GCFStruct_InitListFV(&g->svcList, s_service_list) != 0)
        CDispatcher_SendError2Router(g->owner, s_svc_init);
    else if (GCFStruct_CreateRespHeader(req, &g->histCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespConnectionHistoryGet(s_GAP_ERROR_STATE);
    } else {
        g->f20 = 1;
        ExecConnectionHistoryGet();
    }
    BSS_Unlock();
    return 0;
}
