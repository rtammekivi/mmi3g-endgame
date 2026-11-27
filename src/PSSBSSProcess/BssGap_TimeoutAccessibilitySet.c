/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern const char msg_userdata[] __asm__("s_0836080c");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespAccessibilitySet(const char *error) __asm__("FUN_081aa7c4");

void BssGap_TimeoutAccessibilitySet(void *ud) __asm__("FUN_081ac340");

void BssGap_TimeoutAccessibilitySet(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else
        BssGap_RespAccessibilitySet(s_timeout);
}
