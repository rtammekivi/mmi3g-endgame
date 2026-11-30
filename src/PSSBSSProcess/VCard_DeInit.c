/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad004[0x008 - 0x004];
    void *sysCallMgr;
    void *gcfMsgMgr;
    char pad010[0x014 - 0x010];
    void *eventMgr;
    char pad018[0x0f4 - 0x018];
    void *strArray;
    char pad0f8[0x0fc - 0x0f8];
    void *list;
    char pad100[0x110 - 0x100];
    void *thread;
    void *threadQueue;
    char pad118[0x11c - 0x118];
    void *mutex;
    void *gcf120;
    void *gcf124;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int StarRec_LL_deInit(void **list) __asm__("FUN_08046be0");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sVCard_OppObject_ClearAll(struct VCard *v) __asm__("FUN_0804d084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_08242230");
extern const char msg_sysCallMgr[] __asm__("s_0824226c");
extern const char msg_threadWait[] __asm__("s_082422a0");
extern const char msg_threadDeInit[] __asm__("s_082422e0");
extern const char msg_listDeInit[] __asm__("s_08242324");
extern const char msg_msgQueue[] __asm__("s_0824235c");
extern const char msg_eventMgr[] __asm__("s_08242394");
extern const char msg_mutexDeInit[] __asm__("s_082423cc");
extern const char msg_gcfMsgMgr[] __asm__("s_0824240c");
extern const char msg_strArray[] __asm__("s_0824244c");

int VCard_DeInit(struct VCard **pp) __asm__("FUN_0804c65c");

int VCard_DeInit(struct VCard **pp)
{
    int err = 0;
    struct VCard *c;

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
        if (c->list != 0) {
            sVCard_OppObject_ClearAll(c);
            if (StarRec_LL_deInit(&c->list) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_listDeInit);
            }
        }
        if (c->threadQueue != 0 && MsgQueue_DeInit(&c->threadQueue) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_msgQueue);
        }
        if (c->eventMgr != 0 && EventMgr_DeInit(&c->eventMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_eventMgr);
        }
        if (c->mutex != 0 && StarRec_PAL_MutexDeInit(&c->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_mutexDeInit);
        }
        if (c->gcfMsgMgr != 0) {
            GCFMsgMgr_DiscardAll(c->gcfMsgMgr);
            if (GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
            }
        }
        if (c->strArray != 0 && GCFStrArray_DeInit(&c->strArray) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_strArray);
        }
        if (c->gcf120 != 0)
            GCFStruct_FreeGCFStruct(c->gcf120);
        if (c->gcf124 != 0)
            GCFStruct_FreeGCFStruct(c->gcf124);
        internStarRec_PAL_free(c);
    }
    return err;
}
