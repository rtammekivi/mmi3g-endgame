/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    void *bdm;
    char pad18[0x3f0 - 0x18];
    char remoteAddr[18];
};

struct BdmMsg {
    int type;
    void (*cb)(void);
    void *ctx;
    int flag;
    void *addr;
    int pad[4];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_083662a0");
extern const char s_userdata[] __asm__("s_083662d0");
extern const char s_bdm[] __asm__("s_083662f8");
extern const char s_write[] __asm__("s_08366324");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");

void BssGap_ExecRemoteNameGet(struct BssMsg *m) __asm__("FUN_081b03dc");

void BssGap_ExecRemoteNameGet(struct BssMsg *m)
{
    struct BssGap *g;
    void *bdm;
    struct BdmMsg b;

    if (m == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_handle);
        return;
    }
    g = m->arg;
    if (g != &bssgap) {
        CDispatcher_SendError2Router(bssgap.owner, s_userdata);
        return;
    }
    bdm = g->bdm;
    if (bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_bdm);
        return;
    }
    b.type = 2;
    b.cb = BssGap_BdmCallback;
    b.ctx = g;
    b.addr = bssgap.remoteAddr;
    b.flag = 1;
    if (io_write(bdm, &b, 0) != 0)
        CDispatcher_SendError2Router(g->owner, s_write);
}
