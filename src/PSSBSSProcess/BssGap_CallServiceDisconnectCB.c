/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x59c - 0x24];
    void *discReq;
    void *discTimer;
    int discHandle;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_REASON_OTHER[] __asm__("s_08365938");
extern const char s_device[] __asm__("s_08369134");
extern const char s_instance[] __asm__("s_08369198");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service[] __asm__("s_08366818");
extern const char s_inval_comp[] __asm__("s_083695ac");
extern const char s_inval_call[] __asm__("s_083695e4");
extern const char s_busy[] __asm__("s_0836961c");
extern const char s_create[] __asm__("s_08369654");
extern const char s_hci[] __asm__("s_08369688");
extern const char s_get_device[] __asm__("s_083696c8");
extern const char s_get_instance[] __asm__("s_0836971c");
extern const char s_get_address[] __asm__("s_08369774");
extern const char s_get_service[] __asm__("s_083697cc");
extern const char s_notfound[] __asm__("s_08369824");
extern const char s_evnt[] __asm__("s_08369860");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_CreateResp(void *req, void **call, void (*cb)(void *ud), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespServiceDisconnect(const char *error, const char *reason) __asm__("FUN_081aaf00");
int BssGap_GetServiceConnectionHandle(const char *address, const char *service, const char *local,
                                      const char *remote) __asm__("FUN_081b0270");
void BssGap_TimeoutServiceDisconnect(void *ud) __asm__("FUN_081b065c");
int BssGap_EvntServiceDisconnect(const char *device, int handle) __asm__("FUN_081b2c64");

int BssGap_CallServiceDisconnectCB(struct BssGap *g, void *req) __asm__("FUN_081b2d28");

int BssGap_CallServiceDisconnectCB(struct BssGap *g, void *req)
{
    const char *device = 0;
    const char *instance = 0;
    const char *address = 0;
    const char *service = 0;
    int handle;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->discReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->discReq, BssGap_TimeoutServiceDisconnect, g, 30, &g->discTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_RespServiceDisconnect(s_GAP_ERROR_STATE, s_REASON_OTHER);
    } else if (GCFStruct_GetString(req, s_device, &device) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_device);
        BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
    } else if (GCFStruct_GetString(req, s_instance, &instance) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_instance);
        BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_address);
        BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
    } else if (GCFStruct_GetString(req, s_service, &service) != 0) {
        CDispatcher_SendError2Router(g->owner, s_get_service);
        BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
    } else {
        g->f20 = 1;
        handle = BssGap_GetServiceConnectionHandle(device, instance, address, service);
        if (handle < 1) {
            CDispatcher_SendError2Router(g->owner, s_notfound);
            BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
        } else if (BssGap_EvntServiceDisconnect(device, handle) == 0) {
            CDispatcher_SendError2Router(g->owner, s_evnt);
            BssGap_RespServiceDisconnect(s_GAP_ERROR_DEFAULT, s_REASON_OTHER);
        } else
            g->discHandle = handle;
    }
    BSS_Unlock();
    return 0;
}
