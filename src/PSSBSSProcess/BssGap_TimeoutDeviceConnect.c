/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapDev {
    int f00;
    int f04;
    char addr[6];
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_083645c0");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char msg_resp[] __asm__("s_083645fc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespDeviceConnect(void *addr, const char *error) __asm__("FUN_081ae90c");

void BssGap_TimeoutDeviceConnect(struct BssGapDev *ud) __asm__("FUN_081ae9cc");

void BssGap_TimeoutDeviceConnect(struct BssGapDev *ud)
{
    if (ud == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else if (BssGap_RespDeviceConnect(ud->addr, s_timeout) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_resp);
}
