/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_0838cbd8");
extern const char msg_badType[] __asm__("s_0838cc1c");
extern const char msg_badCtrl[] __asm__("s_0838cc50");

int sMediaPlayer_Reset_CtrlCB(void **m, int *ctrl) __asm__("FUN_081fde24");

int sMediaPlayer_Reset_CtrlCB(void **m, int *ctrl)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (ctrl == 0) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_noCall);
    } else if (ctrl[0] != 5) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_badType);
    } else if (ctrl[1] != 12) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_badCtrl);
    }
    return ret;
}
