/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_noCall[] __asm__("s_083462d0");
extern const char msg_badType[] __asm__("s_0834631c");
extern const char msg_notFound[] __asm__("s_08346358");
extern const char msg_abortFailed[] __asm__("s_083463a4");

int sPCtrl_AbortSysCallCommonCallback(struct PCtrl *m, int *call) __asm__("FUN_0814b638");

int sPCtrl_AbortSysCallCommonCallback(struct PCtrl *m, int *call)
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
