/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x14 - 0x04];
    void *bdm;
};

struct BdmMsg {
    int type;
    void (*cb)(void);
    void *ctx;
    int pad[6];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_083669ec");
extern const char s_userdata[] __asm__("s_08366a1c");
extern const char s_bdm[] __asm__("s_08366a44");
extern const char s_write[] __asm__("s_08366a70");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
void BssGap_BdmCallback(void) __asm__("FUN_081b3cb4");
int BssGap_RespRadioStatusGet(const char *error, int num, void *e) __asm__("FUN_081adc48");

void BssGap_ExecRadioStatusGet(struct BssMsg *m) __asm__("FUN_081b09bc");

void BssGap_ExecRadioStatusGet(struct BssMsg *m)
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
        BssGap_RespRadioStatusGet(s_GAP_ERROR_DEFAULT, 0, 0);
        return;
    }
    b.type = 14;
    b.cb = BssGap_BdmCallback;
    b.ctx = g;
    if (io_write(bdm, &b, 0) != 0) {
        CDispatcher_SendError2Router(g->owner, s_write);
        BssGap_RespRadioStatusGet(s_GAP_ERROR_DEFAULT, 0, 0);
    }
}
