/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08366660");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_reasonOther[] __asm__("s_08365938");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespServiceDisconnect(const char *error, const char *reason) __asm__("FUN_081aaf00") __attribute__((nothrow));

void BssGap_TimeoutServiceDisconnect(void *ud) __asm__("FUN_081b065c");

void BssGap_TimeoutServiceDisconnect(void *ud)
{
    if (ud != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
        return;
    }
    BssGap_RespServiceDisconnect(s_timeout, s_reasonOther);
}
