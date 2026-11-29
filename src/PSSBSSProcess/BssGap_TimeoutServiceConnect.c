/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x594 - 0x04];
    int connectId;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08366274");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void BssGap_RemoveServiceConnection(int id) __asm__("FUN_081a9418");
int BssGap_RespServiceConnect(const char *error) __asm__("FUN_081aadf8");

void BssGap_TimeoutServiceConnect(struct BssGap *ud) __asm__("FUN_081b0394");

void BssGap_TimeoutServiceConnect(struct BssGap *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
    else {
        BssGap_RemoveServiceConnection(ud->connectId);
        BssGap_RespServiceConnect(s_timeout);
    }
}
