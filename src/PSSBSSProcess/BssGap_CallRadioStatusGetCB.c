/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-rerun-cse-after-loop */
struct Gcf;

struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssGapCall {
    struct Gcf *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x5b8 - 0x44];
    struct BssMsg radioMsg;
    struct BssGapCall radio;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_rs_inval_comp[] __asm__("s_08366ee4");
extern const char s_rs_inval_call[] __asm__("s_08366f18");
extern const char s_rs_busy[] __asm__("s_08366f4c");
extern const char s_rs_reset[] __asm__("s_08366f80");
extern const char s_rs_create[] __asm__("s_08366fc8");
extern const char s_rs_hci[] __asm__("s_08366ffc");
extern const char s_rs_send[] __asm__("s_0836703c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int BSS_CreateResp(void *req, struct Gcf **resp, void (*cb)(void *ud), void *ctx, int sec, void **timer) __asm__("FUN_081a8fd4");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespRadioStatusGet(const char *error, int num, void *e) __asm__("FUN_081adc48");
void BssGap_TimeoutRadioStatusGet(void *ud) __asm__("FUN_081b097c");
void BssGap_ExecRadioStatusGet(void *m) __asm__("FUN_081b09bc");
void BssGap_BusyRadioStatusGet(void *comp, void *req) __asm__("FUN_081b0a54");

int BssGap_CallRadioStatusGetCB(struct BssGap *g, void *req) __asm__("FUN_081b0bf4");

int BssGap_CallRadioStatusGetCB(struct BssGap *g, void *req)
{
    struct BssGap *self = g;

    BSS_Lock();
    if (self != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_rs_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(self->owner, s_rs_inval_call);
    else if (self->radio.call != 0) {
        CDispatcher_SendInfo2Router(self->owner, s_rs_busy);
        BssGap_BusyRadioStatusGet(g, req);
    } else if (self->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(self->owner, s_rs_reset);
        BssGap_BusyRadioStatusGet(g, req);
    } else if (!BSS_CreateResp(req, &self->radio.call, BssGap_TimeoutRadioStatusGet, self, 10, &self->radio.timer))
        CDispatcher_SendError2Router(self->owner, s_rs_create);
    else if (self->state == 1) {
        CDispatcher_SendError2Router(self->owner, s_rs_hci);
        BssGap_RespRadioStatusGet(s_GAP_ERROR_STATE, 0, 0);
    } else {
        self->f20 = 1;
        self->radioMsg.arg = self;
        self->radioMsg.fn = BssGap_ExecRadioStatusGet;
        if (!BSS_SendMsg(&self->radioMsg)) {
            CDispatcher_SendError2Router(self->owner, s_rs_send);
            BssGap_RespRadioStatusGet(s_GAP_ERROR_DEFAULT, 0, 0);
        }
    }
    BSS_Unlock();
    return 0;
}
