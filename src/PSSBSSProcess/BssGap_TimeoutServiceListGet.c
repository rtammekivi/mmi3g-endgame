/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08365954");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d) __asm__("FUN_081af7dc");

void BssGap_TimeoutServiceListGet(void *ud) __asm__("FUN_081afc24");

void BssGap_TimeoutServiceListGet(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else
        BssGap_RespServiceListGet(s_timeout, 0, 0, 0, 0);
}
