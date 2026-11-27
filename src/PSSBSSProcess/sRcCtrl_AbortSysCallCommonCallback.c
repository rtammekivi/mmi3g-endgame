/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_noCall[] __asm__("s_082f3718");
extern const char msg_badType[] __asm__("s_082f3764");
extern const char msg_notFound[] __asm__("s_082f37a0");
extern const char msg_abortFailed[] __asm__("s_082f37ec");

int sRcCtrl_AbortSysCallCommonCallback(struct RcCtrl *m, int *call) __asm__("FUN_081044e4");

int sRcCtrl_AbortSysCallCommonCallback(struct RcCtrl *m, int *call)
{
    int ret = 0;
    int r;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else {
        r = GCFMsgMgr_AbortSysCall(m->gcfMsgMgr, call[2]);
        if (r != 0) {
            if (r == 5)
                CDispatcher_SendError2Router(m->owner, msg_notFound);
            else {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_abortFailed);
            }
        }
    }
    return ret;
}
