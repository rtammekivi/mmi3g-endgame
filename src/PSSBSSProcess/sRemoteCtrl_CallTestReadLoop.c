/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sRemoteCtrl_CallTestReadLoop(struct GcfSrv *c, int *msg) __asm__("FUN_080ffc9c");

extern const char msg_trlInvalid[] __asm__("s_082ee8c0");
extern const char msg_trlType[] __asm__("s_082ee8f4");

int sRemoteCtrl_CallTestReadLoop(struct GcfSrv *c, int *msg)
{
    int failed = 0;

    if (c == 0) {
        failed = 1;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(c->owner, msg_trlInvalid);
        failed = 1;
    } else if (*msg != 1) {
        CDispatcher_SendError2Router(c->owner, msg_trlType);
        failed = 1;
    }
    return failed;
}
