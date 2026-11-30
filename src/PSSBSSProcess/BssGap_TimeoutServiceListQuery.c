/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08365d4c");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespServiceListQuery(const char *error, int num, void *list) __asm__("FUN_081af288");

void BssGap_TimeoutServiceListQuery(void *ud) __asm__("FUN_081aff58");

void BssGap_TimeoutServiceListQuery(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else
        BssGap_RespServiceListQuery(s_timeout, 0, 0);
}
