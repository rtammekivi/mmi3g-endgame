/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct RcItem {
    void *data;
};

struct GcfSrv {
    void *owner;
    char pad4[0x08 - 4];
    void *processThread;
    void *processSema;
    int processRunning;
    void *timerThread;
    int timerRunning;
    void *timerSema;
    void *sema20;
    char *name;
    char *writeCallName;
    char *readCallName;
    char *buf30;
    char *buf34;
    char *buf38;
    void *mutex;
    char pad40[0x50 - 0x40];
    char readQueue[0xb0 - 0x50];
    int state;
    void *codecMgr;
    char padB8[0xbc - 0xb8];
    void *timer;
    void *grc;
    void *grcMutex;
    char padC8[0xcc - 0xc8];
    void *mq;
    char padD0[0xd8 - 0xd0];
    void *writeMutex;
    char padDc[0xec - 0xdc];
    char queue[0x348 - 0xec];
    char dnlQueue[0x5d4 - 0x348];
    char *testService;
    char *testAddr;
    char *testPasskey;
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int GRemote_Close(void *grc) __asm__("FUN_081071b8");
int GRemote_DeInit(void *grc) __asm__("FUN_081070f4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct RcItem **item) __asm__("FUN_08047adc");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int Timer_DeInit(void **timer) __asm__("FUN_080472c4");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int RemoteCtrl_DeInit(struct GcfSrv **pc) __asm__("FUN_080fcf18");

int RemoteCtrl_DeInit(struct GcfSrv **pc)
{
    int failed = 0;
    struct GcfSrv *c;
    struct MsgQueueStatus st;
    void *ret = 0;
    struct RcItem *item = 0;
    int i;

    if (pc == 0 || (c = *pc) == 0) {
        failed = 1;
    } else {
        if (c->processRunning != 0) {
            StarRec_PAL_SemaSignal(c->processSema);
            StarRec_PAL_SemaSignal(c->processSema);
            StarRec_PAL_ThreadWait(c->processThread, &ret);
            StarRec_PAL_ThreadDeInit(&c->processThread);
            c->processRunning = 0;
        }
        if (c->timerRunning != 0) {
            StarRec_PAL_SemaSignal(c->timerSema);
            StarRec_PAL_SemaSignal(c->timerSema);
            StarRec_PAL_ThreadWait(c->timerThread, &ret);
            StarRec_PAL_ThreadDeInit(&c->timerThread);
            c->timerRunning = 0;
        }
        if (c->grc != 0) {
            if (c->state == 0)
                GRemote_Close(c->grc);
            GRemote_DeInit(c->grc);
            internStarRec_PAL_free(c->grc);
            c->grc = 0;
        }
        if (c->mq != 0) {
            MsgQueue_GetStatus(c->mq, &st);
            for (i = 0; i < st.count; i++) {
                MsgQueue_ReceiveMsg(c->mq, &item);
                if (item != 0) {
                    if (item->data != 0) {
                        internStarRec_PAL_free(item->data);
                        item->data = 0;
                    }
                    internStarRec_PAL_free(item);
                    item = 0;
                }
            }
            MsgQueue_DeInit(&c->mq);
        }
        MsgQ_DeInit(c->queue);
        MsgQ_DeInit(c->dnlQueue);
        MsgQ_DeInit(c->readQueue);
        if (c->grcMutex != 0)
            StarRec_PAL_MutexDeInit(&c->grcMutex);
        if (c->writeMutex != 0)
            StarRec_PAL_MutexDeInit(&c->writeMutex);
        if (c->mutex != 0)
            StarRec_PAL_MutexDeInit(&c->mutex);
        if (c->codecMgr != 0)
            StarRec_StrCodecMgrDeInit(&c->codecMgr);
        if (c->timer != 0)
            Timer_DeInit(&c->timer);
        if (c->processSema != 0)
            StarRec_PAL_SemaDeInit(&c->processSema);
        if (c->timerSema != 0)
            StarRec_PAL_SemaDeInit(&c->timerSema);
        if (c->sema20 != 0)
            StarRec_PAL_SemaDeInit(&c->sema20);
        if (c->writeCallName != 0) {
            internStarRec_PAL_free(c->writeCallName);
            c->writeCallName = 0;
        }
        if (c->readCallName != 0) {
            internStarRec_PAL_free(c->readCallName);
            c->readCallName = 0;
        }
        if (c->buf30 != 0) {
            internStarRec_PAL_free(c->buf30);
            c->buf30 = 0;
        }
        if (c->buf38 != 0) {
            internStarRec_PAL_free(c->buf38);
            c->buf38 = 0;
        }
        if (c->name != 0) {
            internStarRec_PAL_free(c->name);
            c->name = 0;
        }
        if (c->buf34 != 0) {
            internStarRec_PAL_free(c->buf34);
            c->buf34 = 0;
        }
        if (c->testService != 0) {
            internStarRec_PAL_free(c->testService);
            c->testService = 0;
        }
        if (c->testAddr != 0) {
            internStarRec_PAL_free(c->testAddr);
            c->testAddr = 0;
        }
        if (c->testPasskey != 0) {
            internStarRec_PAL_free(c->testPasskey);
            c->testPasskey = 0;
        }
        internStarRec_PAL_free(c);
        *pc = 0;
    }
    return failed;
}
