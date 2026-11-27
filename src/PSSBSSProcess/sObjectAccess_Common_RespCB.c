/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noEvnt[] __asm__("s_082706ec");

int sObjectAccess_Common_RespCB(void **m, void *ev) __asm__("FUN_0806b228");

int sObjectAccess_Common_RespCB(void **m, void *ev)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_noEvnt);
    }
    return ret;
}
