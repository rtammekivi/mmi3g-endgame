/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad04[0x0c - 0x04];
    int stop;
    void *mutex;
    char pad14[0x18 - 0x14];
    void *buf18;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    char pad28[0x30 - 0x28];
    void *buf30;
    void *buf34;
    char pad38[0x48 - 0x38];
    void *thread;
    void *mq;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int PhoneCtrl_DeInit(struct PhoneCtrl **pp) __asm__("FUN_0813f0e0");

extern const char msg_pcdWait[] __asm__("s_0833452c");
extern const char msg_pcdSignal[] __asm__("s_08334570");
extern const char msg_pcdThreadWait[] __asm__("s_083345b4");
extern const char msg_pcdThreadDeInit[] __asm__("s_083345f8");
extern const char msg_pcdMsgQueue[] __asm__("s_08334640");
extern const char msg_pcdAbortAll[] __asm__("s_0833467c");
extern const char msg_pcdSysCallMgr[] __asm__("s_083346bc");
extern const char msg_pcdEventMgr[] __asm__("s_083346f4");
extern const char msg_pcdGcfMsgMgr[] __asm__("s_08334730");
extern const char msg_pcdMutexDeInit[] __asm__("s_08334770");

int PhoneCtrl_DeInit(struct PhoneCtrl **pp)
{
    int err = 0;
    struct PhoneCtrl *c;

    if (pp == 0 || (c = *pp) == 0)
        err = 1;
    else {
        if (c->mutex != 0) {
            if (StarRec_PAL_MutexWait(c->mutex) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_pcdWait);
            } else {
                c->stop = 1;
                if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(c->owner, msg_pcdSignal);
                }
            }
        } else
            c->stop = 1;
        if (c->thread != 0) {
            if (c->mq != 0)
                MsgQueue_SendMsg(c->mq, 0, 0);
            if (StarRec_PAL_ThreadWait(c->thread, 0) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_pcdThreadWait);
            }
            if (StarRec_PAL_ThreadDeInit(&c->thread) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_pcdThreadDeInit);
            }
        }
        if (c->mq != 0 && MsgQueue_DeInit(&c->mq) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_pcdMsgQueue);
        }
        if (c->sysCallMgr != 0) {
            if (SysCallMgr_AbortAll(c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_pcdAbortAll);
            }
            if (SysCallMgr_DeInit(&c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_pcdSysCallMgr);
            }
        }
        if (c->eventMgr != 0 && EventMgr_DeInit(&c->eventMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_pcdEventMgr);
        }
        if (c->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_pcdGcfMsgMgr);
        }
        if (c->mutex != 0 && StarRec_PAL_MutexDeInit(&c->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_pcdMutexDeInit);
        }
        if (c->buf18 != 0) {
            internStarRec_PAL_free(c->buf18);
            c->buf18 = 0;
        }
        if (c->buf34 != 0)
            internStarRec_PAL_free(c->buf34);
        if (c->buf30 != 0) {
            internStarRec_PAL_free(c->buf30);
            c->buf30 = 0;
        }
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return err;
}
