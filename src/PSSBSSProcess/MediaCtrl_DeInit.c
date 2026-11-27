/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[4];
    int closing;
    void *mutex;
    char pad10[4];
    void *buf14;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    char pad24[8];
    void *buf2c;
};

int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int EventMgr_DeInit(void **m) __asm__("FUN_080488a4");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_mutexWait[] __asm__("s_08386f1c");
extern const char msg_mutexSignal[] __asm__("s_08386f60");
extern const char msg_abortAll[] __asm__("s_08386fa4");
extern const char msg_sysCallDeInit[] __asm__("s_08386fe4");
extern const char msg_eventDeInit[] __asm__("s_0838701c");
extern const char msg_gcfDeInit[] __asm__("s_08387058");
extern const char msg_mutexDeInit[] __asm__("s_08387098");

int MediaCtrl_DeInit(struct MediaCtrl **pp) __asm__("FUN_081faae4");

int MediaCtrl_DeInit(struct MediaCtrl **pp)
{
    int ret = 0;
    struct MediaCtrl *m;

    if (pp == 0 || (m = *pp) == 0) {
        ret = 1;
        goto out;
    }
    if (m->mutex != 0) {
        if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutexWait);
        } else {
            m->closing = 1;
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
            }
        }
    } else
        m->closing = 1;
    if (m->sysCallMgr != 0) {
        if (SysCallMgr_AbortAll(m->sysCallMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_abortAll);
        }
        if (SysCallMgr_DeInit(&m->sysCallMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sysCallDeInit);
        }
    }
    if (m->eventMgr != 0 && EventMgr_DeInit(&m->eventMgr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_eventDeInit);
    }
    if (m->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&m->gcfMsgMgr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_gcfDeInit);
    }
    if (m->mutex != 0 && StarRec_PAL_MutexDeInit(&m->mutex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mutexDeInit);
    }
    if (m->buf14 != 0) {
        internStarRec_PAL_free(m->buf14);
        m->buf14 = 0;
    }
    if (m->buf2c != 0) {
        internStarRec_PAL_free(m->buf2c);
        m->buf2c = 0;
    }
    internStarRec_PAL_free(*pp);
    *pp = 0;
out:
    return ret;
}
