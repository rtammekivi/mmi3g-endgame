/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08367c24");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec") __attribute__((nothrow));

void BssGap_TimeoutSendHCICommand(void *ud) __asm__("FUN_081b15ec");

void BssGap_TimeoutSendHCICommand(void *ud)
{
    if (ud != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
        return;
    }
    BssGap_RespSendHCICommand(s_timeout, 0);
}
