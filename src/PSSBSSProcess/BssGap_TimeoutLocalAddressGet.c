/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char msg_userdata[] __asm__("s_083600c0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespLocalAddressGet(const char *error, const char *address) __asm__("FUN_081ab214") __attribute__((nothrow));

void BssGap_TimeoutLocalAddressGet(void *ud) __asm__("FUN_081abd74");

void BssGap_TimeoutLocalAddressGet(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else
        BssGap_RespLocalAddressGet(s_timeout, 0);
}
