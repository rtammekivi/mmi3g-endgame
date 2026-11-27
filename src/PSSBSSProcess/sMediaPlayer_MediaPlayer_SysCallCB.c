/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_0838c9dc");
extern const char msg_badType[] __asm__("s_0838ca28");

int sMediaPlayer_MediaPlayer_SysCallCB(void **m, int *call) __asm__("FUN_081fdcb0");

int sMediaPlayer_MediaPlayer_SysCallCB(void **m, int *call)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_badType);
    }
    return ret;
}
