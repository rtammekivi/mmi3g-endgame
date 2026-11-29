/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x18 - 0x04];
    void *sdap;
    char pad1c[0x538 - 0x1c];
    char sdAddr[18];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_08365d7c");
extern const char s_userdata[] __asm__("s_08365dac");
extern const char s_sdap[] __asm__("s_08365dd8");
extern const char s_disc[] __asm__("s_08365e18");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int BssGap_ExecServiceDiscovery(void *addr) __asm__("FUN_081a9a38");
int BssGap_RespServiceListQuery(const char *error, int num, void *list) __asm__("FUN_081af288");

void BssGap_ExecServiceListQuery(struct BssMsg *m) __asm__("FUN_081aff98");

void BssGap_ExecServiceListQuery(struct BssMsg *m)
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
    if (g->sdap == 0)
        CDispatcher_SendError2Router(g->owner, s_sdap);
    else if (BssGap_ExecServiceDiscovery(bssgap.sdAddr) != 0)
        return;
    else
        CDispatcher_SendInfo2Router(g->owner, s_disc);
    BssGap_RespServiceListQuery(s_GAP_ERROR_DEFAULT, 0, 0);
}
