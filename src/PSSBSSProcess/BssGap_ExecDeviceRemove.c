/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    void *bdm;
    char pad18[0x2b4 - 0x18];
    char remAddr[18];
};

struct BdmMsg {
    int type;
    void (*cb)(void);
    void *ctx;
    void *addr;
    int pad[5];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_083641dc");
extern const char s_userdata[] __asm__("s_08364208");
extern const char s_notOpen[] __asm__("s_08364230");
extern const char s_write[] __asm__("s_08364260");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int BssGap_RespDeviceRemove(const char *error) __asm__("FUN_081aac3c");

void BssGap_ExecDeviceRemove(struct BssMsg *m) __asm__("FUN_081ae6c4");

void BssGap_ExecDeviceRemove(struct BssMsg *m)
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
        CDispatcher_SendError2Router(g->owner, s_notOpen);
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
        return;
    }
    b.type = 9;
    b.cb = BssGap_BdmCallback;
    b.ctx = g;
    b.addr = bssgap.remAddr;
    if (io_write(bdm, &b, 0) != 0) {
        CDispatcher_SendError2Router(g->owner, s_write);
        BssGap_RespDeviceRemove(s_GAP_ERROR_DEFAULT);
    }
}
