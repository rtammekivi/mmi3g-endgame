/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int hciTimer;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_userdata[] __asm__("s_08367b14");
extern const char s_timeout[] __asm__("s_0835d98c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_CloseBDM(void) __asm__("FUN_081a9828");
int BSS_Shutdown(void) __asm__("FUN_081a8d0c");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec") __attribute__((nothrow));

void BssGap_TimeoutHCIOpen(struct BssGap *ud) __asm__("FUN_081b148c");

void BssGap_TimeoutHCIOpen(struct BssGap *ud)
{
    if (ud != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, msg_userdata);
        return;
    }
    BssGap_CloseBDM();
    BSS_Shutdown();
    BssGap_RespSendHCICommand(s_timeout, 0);
    ud->hciTimer = 0;
}
