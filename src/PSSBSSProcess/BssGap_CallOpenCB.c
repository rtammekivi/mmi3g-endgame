/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct GcfHeader {
    char *name;
};

struct Gcf {
    int f00[3];
    struct GcfHeader *hdr;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    int opened;
    char pad18[0x40 - 0x18];
    int resetOngoing;
    char pad44[0x5c - 0x44];
    struct BssMsg msg;
    void *openReq;
    void *openTimer;
    char pad6c[0x74 - 0x6c];
    void *closeReq;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char *bssgap_names[] __asm__("d_083b5a18");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_inval_comp[] __asm__("s_08368508");
extern const char s_inval_call[] __asm__("s_08368530");
extern const char s_busy[] __asm__("s_0836855c");
extern const char s_close_busy[] __asm__("s_08368584");
extern const char s_reset[] __asm__("s_083685b4");
extern const char s_create[] __asm__("s_083685f4");
extern const char s_open[] __asm__("s_08368624");
extern const char s_sendmsg[] __asm__("s_08368654");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BSS_CreateResp(void *req, void **call, void (*cb)(struct BssGap *g), void *ctx, int sec, void **timer)
    __asm__("FUN_081a8fd4");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespOpen(const char *error) __asm__("FUN_081aa58c");
int BssGap_AddRequest(const char *service, const char *name) __asm__("FUN_081b1c2c");
int BssGap_RemoveRequest(const char *name) __asm__("FUN_081b1ee4");
void BssGap_TimeoutOpen(struct BssGap *g) __asm__("FUN_081b20dc");
void BssGap_WT_Open(struct BssMsg *m) __asm__("FUN_081b353c");

int BssGap_CallOpenCB(struct BssGap *g, struct Gcf *req) __asm__("FUN_081b1f74");

int BssGap_CallOpenCB(struct BssGap *g, struct Gcf *req)
{
    unsigned int i;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->openReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (g->closeReq != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_close_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_reset);
        BssGap_BusyCommon(req);
    } else if (BSS_CreateResp(req, &g->openReq, BssGap_TimeoutOpen, g, 30, &g->openTimer) == 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->opened != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_open);
        BssGap_RespOpen(s_GAP_ERROR_NONE);
    } else {
        for (i = 0; i < 12; i++)
            BssGap_AddRequest(bssgap_names[i], req->hdr->name);
        bssgap.msg.fn = BssGap_WT_Open;
        bssgap.msg.arg = &bssgap;
        if (BSS_SendMsg(&bssgap.msg) == 0) {
            BssGap_RemoveRequest(req->hdr->name);
            CDispatcher_SendError2Router(bssgap.owner, s_sendmsg);
            BssGap_RespOpen(s_GAP_ERROR_DEFAULT);
        }
    }
    BSS_Unlock();
    return 0;
}
