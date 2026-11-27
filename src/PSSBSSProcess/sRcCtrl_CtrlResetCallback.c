/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[4];
    unsigned int closing;
    void *mutex;
    char pad10[8];
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int GCFMsgMgr_DiscardAll(void *m) __asm__("FUN_08046ae4");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_ResetEvent(void) __asm__("FUN_0811c670");

extern const char msg_noCall[] __asm__("s_082f282c");
extern const char msg_badType[] __asm__("s_082f2870");
extern const char msg_badCtrl[] __asm__("s_082f28a4");
extern const char msg_mutexWait[] __asm__("s_082f28d8");
extern const char key_mode[] __asm__("s_082f19d4");
extern const char mode_shutdown[] __asm__("s_082f2924");
extern const char msg_mutexSignal[] __asm__("s_082f2930");
extern const char msg_abortAll[] __asm__("s_082f2980");
extern const char msg_discardAll[] __asm__("s_082f29cc");
extern const char msg_insertFailed[] __asm__("s_082f2154");

int sRcCtrl_CtrlResetCallback(struct RcCtrl *m, int *ctrl) __asm__("FUN_08103b20");

int sRcCtrl_CtrlResetCallback(struct RcCtrl *m, int *ctrl)
{
    int ret = 0;
    const char *mode = 0;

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
        if (m->closing == 0) {
            if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mutexWait);
            } else {
                m->closing = 2;
                if (GCFStruct_GetIdentifier(ctrl, key_mode, &mode) == 0
                    && StarRec_PAL_strcmp(mode, mode_shutdown) == 0)
                    m->closing = 1;
                if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_mutexSignal);
                }
            }
        }
        if (m->closing == 1 || m->closing == 2) {
            if (SysCallMgr_AbortAll(m->sysCallMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_abortAll);
            }
            if (GCFMsgMgr_DiscardAll(m->gcfMsgMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_discardAll);
            }
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, m, sRcCtrl_ResetEvent) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
