/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sRcCtrl_SysCallRcCtrlCallback(struct RcCtrl *rc, int *msg) __asm__("FUN_081032cc");

extern const char msg_rccInvalid[] __asm__("s_082f1d6c");
extern const char msg_rccType[] __asm__("s_082f1db4");

int sRcCtrl_SysCallRcCtrlCallback(struct RcCtrl *rc, int *msg)
{
    int failed = 0;

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rccInvalid);
    } else if (*msg != 1) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rccType);
    }
    return failed;
}
