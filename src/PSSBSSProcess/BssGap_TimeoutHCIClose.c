/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x6c - 0x04];
    struct BssMsg closeMsg;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_userdata[] __asm__("s_08367bd0");
extern const char s_send[] __asm__("s_08367bf8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_ExecHCIClose(struct BssMsg *m) __asm__("FUN_081b14ec");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec") __attribute__((nothrow));

void BssGap_TimeoutHCIClose(struct BssGap *g) __asm__("FUN_081b1574");

void BssGap_TimeoutHCIClose(struct BssGap *g)
{
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_userdata);
        return;
    }
    g->closeMsg.arg = g;
    g->closeMsg.fn = BssGap_ExecHCIClose;
    if (!BSS_SendMsg(&g->closeMsg)) {
        CDispatcher_SendError2Router(g->owner, s_send);
        BssGap_RespSendHCICommand(s_GAP_ERROR_DEFAULT, 0);
    }
}
