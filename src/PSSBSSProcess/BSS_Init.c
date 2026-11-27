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
    int queueSize;
    void *timerCtx;
    struct BssTimer *timers;
    void *timerThread;
    void *workerThread;
    int state;
    int prev;
};

extern struct Bss bss __asm__("d_083b7f28");

extern struct BssMsg bss_trigger __asm__("d_083b5740");
extern int bss_running __asm__("d_083b5748");

extern const char s_exec_inval[] __asm__("s_0835b08c");
extern const char s_exec_bdm[] __asm__("s_0835b0b0");
extern const char s_tthread_send[] __asm__("s_0835b0d4");
extern const char s_wthread_recv[] __asm__("s_0835b100");
extern const char s_wthread_cb[] __asm__("s_0835b130");
extern const char s_notify_full[] __asm__("s_0835b154");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BDM_run(void) __asm__("FUN_081d78e0");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_MsgQueueReceive(void *q, struct BssMsg **msg) __asm__("FUN_08047adc");
int StarRec_PAL_MsgQueueTrySend(void *q, void *msg, int prio) __asm__("FUN_08048c78");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_TimerOpen(void) __asm__("FUN_080482a0");
int StarRec_PAL_TimerInit(void **timer, int ms) __asm__("FUN_08046c88");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, int (*func)(void *), void *arg) __asm__("FUN_08048984");
void bt_setConfig(void *cfg) __asm__("FUN_081d764c");

extern const char s_bss_service[] __asm__("s_0835b044");
extern const char s_msgqueuesize[] __asm__("s_0835b050");
extern const char s_timer_thread[] __asm__("s_0835b060");
extern const char s_worker_thread[] __asm__("s_0835b074");

int BSS_Init(void *owner, void *cfg) __asm__("FUN_081a9140");
int BSS_TimerThread(void *arg) __asm__("FUN_081a92e0");
int BSS_WorkerThread(void *arg) __asm__("FUN_081a9340");
void BSS_ExecTrigger(struct BssMsg *m) __asm__("FUN_081a9288");
void BSS_NotifyEvm(void) __asm__("FUN_081a93d0");

int BSS_Init(void *owner, void *cfg)
{
    int ret = 0;
    int ok;
    if (owner == 0 || cfg == 0)
        goto out;
    if (bss_running != 0)
        goto out;
    bss_running = 1;
    StarRec_PAL_memset(&bss, 0, sizeof bss);
    bss.owner = owner;
    bss.bdm = cfg;
    ok = 0;
    if (Config_GetInt(cfg, s_bss_service, s_msgqueuesize, 0, 1, 1024, 256, &bss.queueSize) == 0)
        ok = 1;
    if (ok && StarRec_PAL_MutexInit(&bss.mutex) == 0 && StarRec_PAL_TimerOpen() == 0
        && StarRec_PAL_TimerInit(&bss.timerCtx, 1000) == 0 && MsgQueue_Init(&bss.queue, bss.queueSize) == 0
        && StarRec_PAL_ThreadInit(&bss.timerThread, s_timer_thread, 3) == 0
        && StarRec_PAL_ThreadCreate(bss.timerThread, BSS_TimerThread, &bss) == 0
        && StarRec_PAL_ThreadInit(&bss.workerThread, s_worker_thread, 3) == 0
        && StarRec_PAL_ThreadCreate(bss.workerThread, BSS_WorkerThread, &bss) == 0) {
        bss.prev = bss.state;
        bss.state = 1;
        ret = 1;
    }
    bt_setConfig(cfg);
out:
    return ret;
}

void BSS_ExecTrigger(struct BssMsg *m)
{
    struct Bss *b = m->arg;
    if (b != &bss)
        CDispatcher_SendError2Router(bss.owner, s_exec_inval);
    else if ((unsigned int)(b->state - 2) <= 1 && BDM_run() != 0)
        CDispatcher_SendError2Router(b->owner, s_exec_bdm);
}

int BSS_TimerThread(void *arg)
{
    if (arg == &bss) {
        do {
            if (MsgQueue_SendMsg(bss.queue, &bss_trigger, 1) != 0)
                CDispatcher_SendError2Router(bss.owner, s_tthread_send);
            else
                StarRec_PAL_msleep(100);
        } while (bss_running > 0);
    }
    return 0;
}

int BSS_WorkerThread(void *arg)
{
    struct BssMsg *m;
    struct BssMsg *p;
    if (arg == &bss) {
        m = 0;
        do {
            if (StarRec_PAL_MsgQueueReceive(bss.queue, &m) != 0)
                CDispatcher_SendError2Router(bss.owner, s_wthread_recv);
            else if ((p = m) != 0) {
                if (p->fn == 0)
                    CDispatcher_SendError2Router(bss.owner, s_wthread_cb);
                else {
                    BSS_Lock();
                    ((void (*)(struct BssMsg *))p->fn)(p);
                    BSS_Unlock();
                }
            }
        } while (bss_running > 0);
    }
    return 0;
}

void BSS_NotifyEvm(void)
{
    if (StarRec_PAL_MsgQueueTrySend(bss.queue, &bss_trigger, 0) == 4)
        CDispatcher_SendError2Router(bss.owner, s_notify_full);
}
