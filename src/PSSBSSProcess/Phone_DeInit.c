/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct PhoneItem {
    void *data;
};

struct sPhoneChan {
    int handle;
    char *data;
    int len;
    int pos;
    int callId;
    int pending;
};

struct sPhone {
    void *owner;
    char pad04[0x08 - 0x04];
    void *thread;
    void *dev;
    void *sema;
    int threadRunning;
    char *buf18;
    const char *addr;
    struct sPhoneChan chan[8];
    int closing;
    char pade4[0xe8 - 0xe4];
    char *bufE8;
    char padec[0xc50 - 0xec];
    void *mutex;
    void *timerC54;
    void *timerC58;
    char padc5c[0xc64 - 0xc5c];
    void *codecMgr;
    void *gcfC68;
    void *gcfC6c;
    void *callMgr;
    void *mq;
    void *writeQueue;
    void *writeThread;
    char padc80[0xeec - 0xc80];
    char *dstAddr;
    void *msgMgr;
    char padef4[0xef8 - 0xef4];
    void *writeSema;
    char padefc[0xf00 - 0xefc];
    char *bufF00;
    char padf04[0xf3c - 0xf04];
    void *strArray;
    char *bufF40;
    char *bufF44;
    char padf48[0xf54 - 0xf48];
    char *bufF54;
    char padf58[0xf90 - 0xf58];
    void *eventMgr;
    char padf94[0x100c - 0xf94];
    void *timer;
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_TimerDeInit(void *timer) __asm__("FUN_08046dbc");
int RcSwdl_TimerClose(void) __asm__("FUN_08047024");
int PhoneDev_Close(void *dev) __asm__("FUN_081590e4");
int PhoneDev_DeInit(void *dev) __asm__("FUN_08158f30");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct PhoneItem **item) __asm__("FUN_08047adc");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int ResponseMgr_DeInit(void **t) __asm__("FUN_0813ecf0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int StarRec_PAL_SemaDeInit(void **sema) __asm__("FUN_080480a8");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int Phone_DeInit(struct sPhone **pp) __asm__("FUN_08120338");

int Phone_DeInit(struct sPhone **pp)
{
    int failed = 0;
    struct sPhone *p;
    struct MsgQueueStatus st;
    void *ret = 0;
    struct PhoneItem *item = 0;
    int i;

    if (pp == 0 || (p = *pp) == 0) {
        failed = 1;
    } else {
        if (p->threadRunning != 0) {
            StarRec_PAL_SemaSignal(p->sema);
            StarRec_PAL_SemaSignal(p->sema);
            StarRec_PAL_ThreadWait(p->thread, &ret);
            StarRec_PAL_ThreadDeInit(&p->thread);
            MsgQueue_SendMsg(p->mq, 0, 0x100);
            StarRec_PAL_ThreadWait(p->writeThread, &ret);
            StarRec_PAL_ThreadDeInit(&p->writeThread);
        }
        if (p->timer != 0)
            StarRec_PAL_TimerDeInit(&p->timer);
        RcSwdl_TimerClose();
        if (p->dev != 0) {
            if (p->closing == 0)
                PhoneDev_Close(p->dev);
            PhoneDev_DeInit(p->dev);
            internStarRec_PAL_free(p->dev);
            p->dev = 0;
        }
        if (p->mq != 0) {
            MsgQueue_GetStatus(p->mq, &st);
            for (i = 0; i < st.count; i++) {
                item = 0;
                MsgQueue_ReceiveMsg(p->mq, &item);
                if (item != 0) {
                    if (item->data != 0) {
                        internStarRec_PAL_free(item->data);
                        item->data = 0;
                    }
                    internStarRec_PAL_free(item);
                    item = 0;
                }
            }
            MsgQueue_DeInit(&p->mq);
        }
        if (p->writeQueue != 0) {
            MsgQueue_GetStatus(p->writeQueue, &st);
            for (i = 0; i < st.count; i++) {
                MsgQueue_ReceiveMsg(p->writeQueue, &item);
                if (item != 0) {
                    if (item->data != 0) {
                        internStarRec_PAL_free(item->data);
                        item->data = 0;
                    }
                    internStarRec_PAL_free(item);
                    item = 0;
                }
            }
            MsgQueue_DeInit(&p->writeQueue);
        }
        if (p->gcfC68 != 0)
            GCFStruct_FreeGCFStruct(p->gcfC68);
        if (p->gcfC6c != 0)
            GCFStruct_FreeGCFStruct(p->gcfC6c);
        if (p->timerC54 != 0)
            ResponseMgr_DeInit(&p->timerC54);
        if (p->timerC58 != 0)
            ResponseMgr_DeInit(&p->timerC58);
        if (p->callMgr != 0) {
            SysCallMgr_AbortAll(p->callMgr);
            SysCallMgr_DeInit(&p->callMgr);
        }
        if (p->eventMgr != 0)
            EventMgr_DeInit(&p->eventMgr);
        if (p->msgMgr != 0)
            GCFMsgMgr_DeInit(&p->msgMgr);
        if (p->writeSema != 0)
            StarRec_PAL_SemaDeInit(&p->writeSema);
        if (p->bufF00 != 0) {
            internStarRec_PAL_free(p->bufF00);
            p->bufF00 = 0;
        }
        if (p->mutex != 0)
            StarRec_PAL_MutexDeInit(&p->mutex);
        if (p->codecMgr != 0)
            StarRec_StrCodecMgrDeInit(&p->codecMgr);
        if (p->sema != 0)
            StarRec_PAL_SemaDeInit(&p->sema);
        for (i = 0; i < 8; i++) {
            if (p->chan[i].data != 0) {
                internStarRec_PAL_free(p->chan[i].data);
                p->chan[i].data = 0;
            }
        }
        if (p->buf18 != 0) {
            internStarRec_PAL_free(p->buf18);
            p->buf18 = 0;
        }
        if (p->addr != 0) {
            internStarRec_PAL_free((void *)p->addr);
            p->addr = 0;
        }
        if (p->bufE8 != 0) {
            internStarRec_PAL_free(p->bufE8);
            p->bufE8 = 0;
        }
        if (p->dstAddr != 0) {
            internStarRec_PAL_free(p->dstAddr);
            p->dstAddr = 0;
        }
        if (p->strArray != 0)
            GCFStrArray_DeInit(&p->strArray);
        if (p->bufF40 != 0) {
            internStarRec_PAL_free(p->bufF40);
            p->bufF40 = 0;
        }
        if (p->bufF44 != 0) {
            internStarRec_PAL_free(p->bufF44);
            p->bufF44 = 0;
        }
        if (p->bufF54 != 0) {
            internStarRec_PAL_free(p->bufF54);
            p->bufF54 = 0;
        }
        internStarRec_PAL_free(p);
        *pp = 0;
    }
    return failed;
}
