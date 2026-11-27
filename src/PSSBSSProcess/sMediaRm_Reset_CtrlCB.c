/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_0838ec44");
extern const char msg_badType[] __asm__("s_0838ec84");
extern const char msg_badCtrl[] __asm__("s_0838ecb4");

int sMediaRm_Reset_CtrlCB(void **m, int *ctrl) __asm__("FUN_082000e8");

int sMediaRm_Reset_CtrlCB(void **m, int *ctrl)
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
