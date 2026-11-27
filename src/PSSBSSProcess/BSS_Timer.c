/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void *fn;
    void *arg;
};

struct BssTimer {
    void (*cb)(void *ctx);
    void *ctx;
    int id;
    struct BssMsg msg;
    struct BssTimer *next;
};

struct Bss {
    void *owner;
    void *bdm;
    void *mutex;
    void *queue;
    int f10;
    void *timerCtx;
    struct BssTimer *timers;
    int f1c;
    int f20;
    int state;
    int prev;
};

extern struct Bss bss __asm__("d_083b7f28");

extern const char s_start_inval[] __asm__("s_0835ae50");
extern const char s_start_calloc[] __asm__("s_0835ae78");
extern const char s_start_timer[] __asm__("s_0835aea8");
extern const char s_stop_inval[] __asm__("s_0835aedc");
extern const char s_stop_timer[] __asm__("s_0835af04");
extern const char s_resp_inval[] __asm__("s_0835af38");
extern const char s_resp_hdr[] __asm__("s_0835af60");
extern const char s_resp_timer[] __asm__("s_0835af98");
extern const char s_worker_null[] __asm__("s_0835afc4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_TimerStart(void *ctx, int ms, int (*cb)(int id, struct BssTimer *t), struct BssTimer *t, int *id) __asm__("FUN_08046b00");
int StarRec_PAL_TimerStop(void *ctx, int id) __asm__("FUN_0804855c");
int BSS_timerCb(int id, struct BssTimer *t) __asm__("FUN_081a90cc");
void BSS_workerCb(struct BssMsg *m) __asm__("FUN_081a907c");
int GCFStruct_CreateRespHeader(void *a, void *b) __asm__("FUN_080489a0");
int BSS_CreateResp(void *a, void *b, void (*cb)(void *ctx), void *ctx, int sec, struct BssTimer **h) __asm__("FUN_081a8fd4");

int BSS_StartTimer(void (*cb)(void *ctx), void *ctx, int sec, struct BssTimer **h) __asm__("FUN_081a8e84");
int BSS_StopTimer(struct BssTimer *t) __asm__("FUN_081a8f78");

int BSS_StartTimer(void (*cb)(void *ctx), void *ctx, int sec, struct BssTimer **h)
{
    struct BssTimer *t = 0;
    if (cb == 0 || sec <= 0 || h == 0) {
        CDispatcher_SendError2Router(bss.owner, s_start_inval);
        return 0;
    }
    for (t = bss.timers; t != 0; t = t->next)
        if (t->cb == 0 && t->ctx == 0 && t->msg.fn == 0 && t->msg.arg == 0)
            break;
    if (t == 0) {
        t = StarRec_PAL_calloc(1, sizeof *t);
        if (t == 0) {
            CDispatcher_SendError2Router(bss.owner, s_start_calloc);
            return 0;
        }
        t->next = bss.timers;
        bss.timers = t;
    }
    t->ctx = ctx;
    t->cb = cb;
    t->msg.fn = 0;
    t->msg.arg = 0;
    *h = t;
    if (StarRec_PAL_TimerStart(bss.timerCtx, sec * 1000, BSS_timerCb, t, &t->id) == 0)
        return 1;
    CDispatcher_SendError2Router(bss.owner, s_start_timer);
    t->cb = 0;
    t->ctx = 0;
    *h = 0;
    return 0;
}

int BSS_StopTimer(struct BssTimer *t)
{
    if (t == 0) {
        CDispatcher_SendError2Router(bss.owner, s_stop_inval);
        return 0;
    }
    if (StarRec_PAL_TimerStop(bss.timerCtx, t->id) != 0) {
        CDispatcher_SendError2Router(bss.owner, s_stop_timer);
        return 0;
    }
    t->cb = 0;
    t->ctx = 0;
    return 1;
}

int BSS_CreateResp(void *a, void *b, void (*cb)(void *ctx), void *ctx, int sec, struct BssTimer **h)
{
    int ret = 0;
    if (a == 0 || b == 0 || cb == 0 || sec <= 0 || h == 0)
        CDispatcher_SendError2Router(bss.owner, s_resp_inval);
    else if (GCFStruct_CreateRespHeader(a, b) != 0)
        CDispatcher_SendError2Router(bss.owner, s_resp_hdr);
    else if (BSS_StartTimer(cb, ctx, sec, h) == 0)
        CDispatcher_SendError2Router(bss.owner, s_resp_timer);
    else
        ret = 1;
    return ret;
}

void BSS_workerCb(struct BssMsg *m)
{
    struct BssTimer *t;
    if (m == 0 || (t = m->arg) == 0) {
        CDispatcher_SendError2Router(bss.owner, s_worker_null);
        return;
    }
    if (t->cb != 0) {
        t->cb(t->ctx);
        t->ctx = 0;
        t->cb = 0;
    }
    t->msg.arg = 0;
    t->msg.fn = 0;
}

