/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_noCall[] __asm__("s_0838cc84");
extern const char msg_badType[] __asm__("s_0838ccc8");
extern const char msg_notFound[] __asm__("s_0838cd00");
extern const char msg_abortFailed[] __asm__("s_0838cd44");

int sMediaPlayer_Common_AbortCB(struct MediaPlayer *m, int *call) __asm__("FUN_081fde80");

int sMediaPlayer_Common_AbortCB(struct MediaPlayer *m, int *call)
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
