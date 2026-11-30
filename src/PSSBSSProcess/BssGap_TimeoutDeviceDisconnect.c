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
extern const char msg_userdata[] __asm__("s_08364934");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char msg_resp[] __asm__("s_08364974");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespDeviceDisconnect(void *addr, const char *error) __asm__("FUN_081aeba8");

void BssGap_TimeoutDeviceDisconnect(struct BssGapDev *ud) __asm__("FUN_081aec68");

void BssGap_TimeoutDeviceDisconnect(struct BssGapDev *ud)
{
    if (ud == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else if (BssGap_RespDeviceDisconnect(ud->addr, s_timeout) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_resp);
}
