/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x6c - 0x04];
    struct BssMsg closeMsg;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_tc_invalid[] __asm__("s_0835edf4");
extern const char s_tc_send[] __asm__("s_0835ee18");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssGap_ExecClose(void *arg) __asm__("FUN_081af8b8");
int BssGap_RespClose(const char *error) __asm__("FUN_081aa628");

void BssGap_TimeoutClose(struct BssGap *g) __asm__("FUN_081ab19c");

void BssGap_TimeoutClose(struct BssGap *g)
{
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_tc_invalid);
        return;
    }
    g->closeMsg.fn = BssGap_ExecClose;
    g->closeMsg.arg = g;
    if (!BSS_SendMsg(&g->closeMsg)) {
        CDispatcher_SendError2Router(g->owner, s_tc_send);
        BssGap_RespClose(s_GAP_ERROR_DEFAULT);
    }
}
