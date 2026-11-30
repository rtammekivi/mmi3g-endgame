/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad004[0x008 - 0x004];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    char pad014[0x01c - 0x014];
    void *sharedMem;
    char pad020[0x0cc - 0x020];
    void *strArray;
    char pad0d0[0x37c - 0x0d0];
    struct {
        void *mutex;
        void *queue;
    } mq;
    void *buf;
    char pad388[0x7d4 - 0x388];
    void *thread;
    void *threadQueue;
    void *mutex;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int SharedMemAccess_Destroy(void **pp) __asm__("FUN_0805c768");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_0824ab24");
extern const char msg_sysCallMgr[] __asm__("s_0824ab64");
extern const char msg_eventMgr[] __asm__("s_0824ab9c");
extern const char msg_gcfMsgMgr[] __asm__("s_0824abd8");
extern const char msg_sharedMem[] __asm__("s_0824ac18");
extern const char msg_msgQueue[] __asm__("s_0824ac5c");
extern const char msg_threadWait[] __asm__("s_0824ac98");
extern const char msg_threadDeInit[] __asm__("s_0824acdc");
extern const char msg_msgQueue2[] __asm__("s_0824ad24");
extern const char msg_mutexDeInit[] __asm__("s_0824ad64");
extern const char msg_strArray[] __asm__("s_0824ada8");

int Phonebook_DeInit(struct Phonebook **pp) __asm__("FUN_08051d80");

int Phonebook_DeInit(struct Phonebook **pp)
{
    int err = 0;
    struct Phonebook *c;

    if (pp == 0 || (c = *pp) == 0)
        err = 1;
    else {
        if (c->sysCallMgr != 0) {
            if (SysCallMgr_AbortAll(c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_abortAll);
            }
            if (SysCallMgr_DeInit(&c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_sysCallMgr);
            }
        }
        if (c->eventMgr != 0 && EventMgr_DeInit(&c->eventMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_eventMgr);
        }
        if (c->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
        }
        if (c->sharedMem != 0 && SharedMemAccess_Destroy(&c->sharedMem) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_sharedMem);
        }
        if (c->mq.queue != 0 && MsgQueue_DeInit(&c->mq.queue) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_msgQueue);
        }
        if (c->thread != 0) {
            if (c->threadQueue != 0)
                MsgQueue_SendMsg(c->threadQueue, 0, 0);
            if (StarRec_PAL_ThreadWait(c->thread, 0) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_threadWait);
            }
            if (StarRec_PAL_ThreadDeInit(&c->thread) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_threadDeInit);
            }
        }
        if (c->threadQueue != 0 && MsgQueue_DeInit(&c->threadQueue) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_msgQueue2);
        }
        if (c->mutex != 0 && StarRec_PAL_MutexDeInit(&c->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_mutexDeInit);
        }
        if (c->strArray != 0 && GCFStrArray_DeInit(&c->strArray) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_strArray);
        }
        if (c->buf != 0) {
            internStarRec_PAL_free(c->buf);
            c->buf = 0;
        }
        internStarRec_PAL_free(c);
    }
    return err;
}
