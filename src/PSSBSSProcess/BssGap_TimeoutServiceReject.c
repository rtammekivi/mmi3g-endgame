/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x5b4 - 0x04];
    int rejectId;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08366690");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespServiceReject(const char *error) __asm__("FUN_081ab030");

void BssGap_TimeoutServiceReject(struct BssGap *ud) __asm__("FUN_081b069c");

void BssGap_TimeoutServiceReject(struct BssGap *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else {
        ud->rejectId = -1;
        BssGap_RespServiceReject(s_timeout);
    }
}
