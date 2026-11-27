/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern const char msg_userdata[] __asm__("s_08360ba0");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespSecurityModeSet(const char *error) __asm__("FUN_081aa860");

void BssGap_TimeoutSecurityModeSet(void *ud) __asm__("FUN_081ac5e4");

void BssGap_TimeoutSecurityModeSet(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else
        BssGap_RespSecurityModeSet(s_timeout);
}
