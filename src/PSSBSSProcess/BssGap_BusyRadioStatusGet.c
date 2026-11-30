/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_error[] __asm__("s_0835de5c");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_address_list[] __asm__("s_08362e20");
extern const char s_role_list[] __asm__("s_08362e88");
extern const char s_quality_list[] __asm__("s_08362f00");
extern const char s_rssi_list[] __asm__("s_08362f70");
extern const char s_txpwr_list[] __asm__("s_08362fd0");
extern const char s_create[] __asm__("s_08366a9c");
extern const char s_init_address[] __asm__("s_08366ad8");
extern const char s_init_role[] __asm__("s_08366b30");
extern const char s_init_quality[] __asm__("s_08366b90");
extern const char s_init_rssi[] __asm__("s_08366bec");
extern const char s_init_txpwr[] __asm__("s_08366c40");
extern const char s_append_error[] __asm__("s_08366c98");
extern const char s_append_address[] __asm__("s_08366cec");
extern const char s_append_role[] __asm__("s_08366d40");
extern const char s_append_quality[] __asm__("s_08366d9c");
extern const char s_append_rssi[] __asm__("s_08366df8");
extern const char s_append_txpwr[] __asm__("s_08366e4c");
extern const char s_send[] __asm__("s_08366ea0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

void BssGap_BusyRadioStatusGet(struct BssGap *g, void *req) __asm__("FUN_081b0a54");

void BssGap_BusyRadioStatusGet(struct BssGap *g, void *req)
{
    void *resp = 0;
    void *address = 0;
    void *role = 0;
    void *quality = 0;
    void *rssi = 0;
    void *txpwr = 0;

    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_create);
    else if (GCFStruct_InitListFV(&address, s_address_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_address);
    else if (GCFStruct_InitListFV(&role, s_role_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_role);
    else if (GCFStruct_InitListFV(&quality, s_quality_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_quality);
    else if (GCFStruct_InitListFV(&rssi, s_rssi_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_rssi);
    else if (GCFStruct_InitListFV(&txpwr, s_txpwr_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_init_txpwr);
    else if (GCFStruct_AppendIdentFV(resp, s_error, s_GAP_ERROR_BUSY) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_error);
    else if (GCFStruct_AppendFV(resp, address) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_address);
    else if (GCFStruct_AppendFV(resp, role) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_role);
    else if (GCFStruct_AppendFV(resp, quality) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_quality);
    else if (GCFStruct_AppendFV(resp, rssi) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_rssi);
    else if (GCFStruct_AppendFV(resp, txpwr) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_append_txpwr);
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(bssgap.owner, s_send);
    }
}
