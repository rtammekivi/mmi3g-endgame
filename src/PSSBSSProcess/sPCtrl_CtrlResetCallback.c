/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[8];
    int closing;
    void *mutex;
    char pad14[8];
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Ctrl_ResetCB(void) __asm__("FUN_08141098");

extern const char msg_noCall[] __asm__("s_08343ffc");
extern const char msg_badType[] __asm__("s_0834403c");
extern const char msg_badCtrl[] __asm__("s_08344070");
extern const char msg_mutexWait[] __asm__("s_083440a4");
extern const char msg_mutexSignal[] __asm__("s_083440f0");
extern const char msg_abortAll[] __asm__("s_0834413c");
extern const char msg_discardAll[] __asm__("s_08344184");
extern const char msg_insertFailed[] __asm__("s_08343c3c");

int sPCtrl_CtrlResetCallback(struct PhoneCtrl *m, int *ctrl) __asm__("FUN_0814a1a8");

int sPCtrl_CtrlResetCallback(struct PhoneCtrl *m, int *ctrl)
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
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, m, PCtrl_GcfMsgMgr_Ctrl_ResetCB) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
