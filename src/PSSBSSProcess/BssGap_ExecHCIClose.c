/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_08367b38");
extern const char s_userdata[] __asm__("s_08367b60");
extern const char s_closeBdm[] __asm__("s_08367b84");
extern const char s_shutdown[] __asm__("s_08367ba8");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_CloseBDM(void) __asm__("FUN_081a9828");
int BSS_Shutdown(void) __asm__("FUN_081a8d0c");
int BssGap_RespSendHCICommand(const char *error, void *data) __asm__("FUN_081b12ec") __attribute__((nothrow));

void BssGap_ExecHCIClose(struct BssMsg *m) __asm__("FUN_081b14ec");

void BssGap_ExecHCIClose(struct BssMsg *m)
{
    struct BssGap *g;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_handle);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_userdata);
        return;
    }
    if (BssGap_CloseBDM() == 0)
        CDispatcher_SendError2Router(g->owner, s_closeBdm);
    if (BSS_Shutdown() == 0)
        CDispatcher_SendError2Router(g->owner, s_shutdown);
    BssGap_RespSendHCICommand(s_GAP_ERROR_NONE, 0);
}
