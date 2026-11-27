/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_083542d8");
extern const char msg_badType[] __asm__("s_08354314");

int sDun_Common_AbortCB(struct Dun *m, int *call) __asm__("FUN_081667b0");

int sDun_Common_AbortCB(struct Dun *m, int *call)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    }
    return ret;
}
