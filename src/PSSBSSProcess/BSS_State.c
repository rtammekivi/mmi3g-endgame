/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct BssTimer {
    void (*cb)(void *ctx);
    void *ctx;
    int id;
    int f0c;
    int f10;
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

extern const char s_startup_noinit[] __asm__("s_0835ad04");
extern const char s_startup_up[] __asm__("s_0835ad28");
extern const char s_startup_bdm[] __asm__("s_0835ad48");
extern const char s_shutdown_down[] __asm__("s_0835ad6c");
extern const char s_shutdown_bdm[] __asm__("s_0835ad90");
extern const char s_diag_noinit[] __asm__("s_0835adb8");
extern const char s_diag_already[] __asm__("s_0835ade4");
extern const char s_diag_notin[] __asm__("s_0835ae1c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
long long CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int BDM_init(void *p) __asm__("FUN_081d7664");
int BDM_deInit(void) __asm__("FUN_081d7830");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");

int BSS_Startup(void) __asm__("FUN_081a8c98");
int BSS_Shutdown(void) __asm__("FUN_081a8d0c");
int BSS_EnterDiagState(void) __asm__("FUN_081a8d70");
int BSS_LeaveDiagState(void) __asm__("FUN_081a8dc8");
int BSS_SendMsg(void *msg) __asm__("FUN_081a8dfc");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BSS_GetState(void) __asm__("FUN_081a8e6c");

int BSS_Startup(void)
{
    struct Bss *b = &bss;
    int ret = 1;
    if (b->state == 0) {
        CDispatcher_SendError2Router(b->owner, s_startup_noinit);
        ret = 0;
    } else if (b->state == 2)
        CDispatcher_SendInfo2Router(b->owner, s_startup_up);
    else if (BDM_init(b->bdm) != 0) {
        CDispatcher_SendError2Router(b->owner, s_startup_bdm);
        ret = 0;
    } else {
        b->prev = b->state;
        b->state = 2;
    }
    return ret;
}

int BSS_Shutdown(void)
{
    struct Bss *b = &bss;
    int ret = 1;
    if (b->state != 2)
        CDispatcher_SendInfo2Router(b->owner, s_shutdown_down);
    else if (BDM_deInit() != 0) {
        ret = 0;
        CDispatcher_SendError2Router(b->owner, s_shutdown_bdm);
    } else {
        b->prev = b->state;
        b->state = 1;
    }
    return ret;
}

int BSS_EnterDiagState(void)
{
    struct Bss *b = &bss;
    int ret = 1;
    int st = b->state;
    if (st == 0) {
        ret = 0;
        CDispatcher_SendError2Router(b->owner, s_diag_noinit);
    } else if (st == 3)
        CDispatcher_SendInfo2Router(b->owner, s_diag_already);
    else {
        b->prev = st;
        b->state = 3;
    }
    return ret;
}

int BSS_LeaveDiagState(void)
{
    struct Bss *b = &bss;
    if (b->state != 3)
        CDispatcher_SendInfo2Router(b->owner, s_diag_notin);
    else
        b->state = b->prev;
    return 1;
}

int BSS_SendMsg(void *msg)
{
    int ret = 0;
    if (MsgQueue_SendMsg(bss.queue, msg, 2) == 0)
        ret = 1;
    return ret;
}

void BSS_Lock(void)
{
    StarRec_PAL_MutexWait(bss.mutex);
}

void BSS_Unlock(void)
{
    StarRec_PAL_MutexSignal(bss.mutex);
}

int BSS_GetState(void)
{
    return bss.state;
}
