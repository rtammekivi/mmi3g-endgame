/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[4];
    int closing;
    void *mutex;
    char pad10[8];
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMCtrl_ResetEvent(void) __asm__("FUN_0822a548");

extern const char msg_noCall[] __asm__("s_08389728");
extern const char msg_badType[] __asm__("s_08389768");
extern const char msg_badCtrl[] __asm__("s_0838979c");
extern const char msg_mutexWait[] __asm__("s_083897d0");
extern const char msg_mutexSignal[] __asm__("s_0838981c");
extern const char msg_abortAll[] __asm__("s_08389868");
extern const char msg_discardAll[] __asm__("s_083898b0");
extern const char msg_insertFailed[] __asm__("s_08389368");

int sMCtrl_CtrlResetCallback(struct MediaCtrl *m, int *ctrl) __asm__("FUN_081fc330");

int sMCtrl_CtrlResetCallback(struct MediaCtrl *m, int *ctrl)
{
    int ret = 0;
    int state = 0;

    if (m == 0)
        ret = 1;
    else if (ctrl == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (ctrl[0] != 5) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (ctrl[1] != 12) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCtrl);
    } else {
        if (StarRec_PAL_MutexWait(m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutexWait);
        } else {
            if (m->closing == 0) {
                m->closing = 2;
                state = 2;
            }
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
            }
        }
        if (state == 2) {
            if (SysCallMgr_AbortAll(m->sysCallMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_abortAll);
            }
            if (GCFMsgMgr_DiscardAll(m->gcfMsgMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_discardAll);
            }
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, m, sMCtrl_ResetEvent) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
