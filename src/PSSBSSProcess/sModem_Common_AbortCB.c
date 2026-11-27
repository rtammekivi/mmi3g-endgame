/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_08352d30");
extern const char msg_badType[] __asm__("s_08352d70");

int sModem_Common_AbortCB(void **m, int *call) __asm__("FUN_08165070");

int sModem_Common_AbortCB(void **m, int *call)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_noCall);
    } else if (*call != 3) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_badType);
    }
    return ret;
}
